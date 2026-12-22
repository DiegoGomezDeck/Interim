#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "fakes/ROSAdapterFake.hpp"
#include "microcode/Task.hpp"
#include "orbit/JumperedROSCable.hpp"
#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"
#include "timing/Scheduler.hpp"

#include <stddef.h>
#include <vector>


static const unsigned short RESET         = 1;
static const unsigned short WHICH         = 4;
static const unsigned short CLRFRESH      = 2;
static const unsigned short GOAWAY        = 010;
static const unsigned short CLRBEHIND     = 020;
static const unsigned short SLOTTAKE      = 0100;
static const unsigned short ESS           = 0200;
static const int            AUX_SHIFT     = 8;
static const unsigned short NIBBLE        = 017;
static const unsigned short BEHIND        = 020;
static const unsigned short INCON         = 0100;
static const unsigned short PRINTERS      = 04;
static const unsigned short SOFTWARE_BOOT = 0100000;

static void run(Scheduler& scheduler, long long cycles) {
  for (long long cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static int readsUntilSwitch(OrbitController& orbit) {
  const unsigned short incon = orbit.status() & INCON;
  int                  reads = 0;
  while ((orbit.status() & INCON) == incon) {
    orbit.outputData();
    reads++;
  }
  return reads;
}

static std::vector<unsigned short> nextBand(OrbitController& orbit) {
  const int                   bandWords = 010000;
  std::vector<unsigned short> band;
  readsUntilSwitch(orbit);
  orbit.outputData();
  for (int word = 0; word < bandWords; word++) {
    band.push_back(orbit.outputData());
  }
  return band;
}

static size_t bandWord(int x, int word) {
  const int scanLineWords = 0400;
  return (size_t) (x * scanLineWords + word);
}

static void inkAllOnes(OrbitController& orbit) {
  const int            scanLines = 16;
  const int            xShift    = 12;
  const unsigned short allOnes   = 0177777;
  for (int x = 0; x < scanLines; x++) {
    orbit.xy((unsigned short) (x << xShift));
    orbit.ink(allOnes);
  }
}

static unsigned short auxControl(int value) {
  return (unsigned short) (value << AUX_SHIFT);
}

TEST_CASE("OrbitController after a RESET reports OrbitStatus 40B: stableROS on, and badROS, INCON, BEHIND and the ROS status nibble off, the values OrbitTest test 0 checks (Orbit guide 1.5 RESET and OrbitStatus; OrbitTest doc, test 0)") {
  const unsigned short stableROS = 0000040;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  CHECK(orbit.status() == stableROS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's OrbitControl with ESS and SLOTTAKE (300B) gives the output to the adapter, and with ESS alone (200B) takes it back, as ESS enables changing SLOTTAKE (Orbit guide 1.5; ContrAlto 2 clears it only on RESET)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(ESS | SLOTTAKE);
  CHECK(orbit.slotTake());
  orbit.control(ESS);
  CHECK_FALSE(orbit.slotTake());
  orbit.control(SLOTTAKE);
  CHECK_FALSE(orbit.slotTake());
  orbit.control(ESS | SLOTTAKE);
  orbit.control(RESET);
  CHECK_FALSE(orbit.slotTake());
}

TEST_CASE("OrbitController's OrbitStatus shows in bits 12-15 the adapter status bits 4a to 4a+3 of the address a that OrbitControl last set with WHICH off (Orbit guide 1.5 WHICH and ROSStatus)") {
  const int       address = 5;
  const int       fa      = 7;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  ROSAdapterFake  ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(auxControl(address));
  CHECK((orbit.status() & NIBBLE) == address);
  orbit.control(auxControl(fa) | WHICH);
  CHECK((orbit.status() & NIBBLE) == address);
}

TEST_CASE("OrbitController's STARTF with SIO bit 13 (4) sets RUN and wakes the Orbit task, and OrbitBlock clears RUN and the wakeup (Orbit guide 1.9 Wakeups; manual appendix C SIO)") {
  const unsigned short printers       = 04;
  const unsigned short printersAndOne = 05;
  const unsigned short bit15          = 01;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.startf(printers);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
  orbit.block();
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.startf(printersAndOne);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
  orbit.block();
  orbit.startf(bit15);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController with setGOAWAY (10B) stops waking the Orbit task until a STARTF clears GOAWAY, as orbitmc.mu's ORREF says a StartIO hastens the wakeup (Orbit guide 1.9; orbitmc.mu ORREF)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.startf(PRINTERS);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's STARTF clears IACS, which OrbitDBCWidthSet set (Orbit guide 1.9 IACS; 1.5 OrbitDBCWidthSet: 'IACS is cleared by StartIO(4)')") {
  const unsigned short dbcWidth = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.dbcWidthSet(dbcWidth);
  CHECK(orbit.iacs());
  orbit.startf(PRINTERS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's boot, the Alto's reset, clears RUN and the Orbit task's wakeup (Orbit guide 1.9: 'Whenever the Alto is reset (bootstrapped), the RUN condition is turned off')") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.boot();
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController boots on the emulator's STARTF with the software boot bit, 100000B, which resets the Alto as the boot button does, clearing RUN and the Orbit task's wakeup (manual 9.2.2, appendix C; Orbit guide 1.9: 'Whenever the Alto is reset (bootstrapped), the RUN condition is turned off')") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.startf(SOFTWARE_BOOT);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's RESET clears IACS and GOAWAY, so that the Orbit task wakes again while RUN is on (Orbit guide 1.9: IACS 'also cleared by ... reseting Orbit', GOAWAY 'cleared by a buffer switch or by an Orbit reset')") {
  const unsigned short dbcWidth = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.startf(PRINTERS);
  orbit.dbcWidthSet(dbcWidth);
  orbit.control(GOAWAY);
  orbit.control(RESET);
  CHECK_FALSE(orbit.iacs());
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController raises REFRESH 2 ms after power-on, at the end of cycle 11765, and every 2 ms after that, at the end of cycle 23530, RUN on or off, and CLRFRESH (2) clears it without moving the timer (Orbit guide 1.9: 'REFRESH Set every 2 ms. by a timer, Cleared by the CLRFRESH bit'; OrbitTest doc, test 1)") {
  const long long firstRefresh  = 11765;
  const long long secondRefresh = 23530;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.reset();
  run(scheduler, firstRefresh - 1);
  CHECK_FALSE(orbit.refresh());
  scheduler.cycle();
  CHECK(orbit.refresh());
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
  orbit.control(CLRFRESH);
  CHECK_FALSE(orbit.refresh());
  run(scheduler, secondRefresh - firstRefresh - 1);
  CHECK_FALSE(orbit.refresh());
  scheduler.cycle();
  CHECK(orbit.refresh());
}

TEST_CASE("OrbitController wakes the Orbit task on REFRESH even with GOAWAY set, while RUN is on (Orbit guide 1.9 wakeup condition: RUN and [REFRESH=1 or GOAWAY=0])") {
  const long long firstRefresh = 11765;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.reset();
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  run(scheduler, firstRefresh);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
  orbit.control(GOAWAY | CLRFRESH);
  CHECK_FALSE(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's OrbitOutputData reads (400B-FA)*16 = 4096 words with FA 0 before INCON changes, and BEHIND sets because GOAWAY was off, as OrbitTest test 4 checks (Orbit guide 1.2, 1.5 INCON and BEHIND; OrbitTest doc, test 4)") {
  const int       wordsOfFA0 = 010000;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  CHECK(readsUntilSwitch(orbit) == wordsOfFA0);
  CHECK((orbit.status() & BEHIND) != 0);
}

TEST_CASE("OrbitController's OrbitOutputData reads (400B-FA)*16 = 128 words with FA 370B between two buffer switches, once in sync, as OrbitTest test 4 parameter set 2 reads 200B words (Orbit guide 1.2, 1.8; OrbitTest doc, test 4; ContrAlto 2 oracle)") {
  const int       fa370     = 0370;
  const int       wordsOfFA = 0200;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.control(auxControl(fa370) | WHICH);
  readsUntilSwitch(orbit);
  CHECK(readsUntilSwitch(orbit) == wordsOfFA);
}

TEST_CASE("OrbitController examines FA only after the last 16 bits of a scan-line: FA 370B set after the first word still reads scan-line 0 whole, 400B words, and 10B words of each of the other 15, 570B in all (Orbit guide 1.8)") {
  const int       fa370       = 0370;
  const int       firstWord   = 1;
  const int       wordsToRead = 0570;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.outputData();
  orbit.control(auxControl(fa370) | WHICH);
  CHECK(firstWord + readsUntilSwitch(orbit) == wordsToRead);
}

TEST_CASE("OrbitController with GOAWAY set before the switch keeps BEHIND off, and the switch clears GOAWAY, waking the Orbit task again (Orbit guide 1.5 BEHIND, 1.9 GOAWAY: 'The buffer switch will turn off GOAWAY')") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.startf(PRINTERS);
  orbit.control(GOAWAY);
  readsUntilSwitch(orbit);
  CHECK((orbit.status() & BEHIND) == 0);
  CHECK(wakeups.hasWakeup(Task::ORBIT));
}

TEST_CASE("OrbitController's OrbitControl with clrBEHIND (20B) clears BEHIND (Orbit guide 1.5 clrBEHIND)") {
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  readsUntilSwitch(orbit);
  orbit.control(CLRBEHIND);
  CHECK((orbit.status() & BEHIND) == 0);
}

TEST_CASE("OrbitController's RESET sets FA to 0 and assigns buffer A to the image buffer: INCON 0, and 4096 words to read before the next switch (Orbit guide 1.5 RESET: 'FA_0, SLOTTAKE_0, band buffer A is assigned to the image buffer')") {
  const int       fa370      = 0370;
  const int       wordsOfFA0 = 010000;
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit(&scheduler, &wakeups, &ros);
  orbit.control(auxControl(fa370) | WHICH);
  readsUntilSwitch(orbit);
  orbit.outputData();
  orbit.control(RESET);
  CHECK((orbit.status() & INCON) == 0);
  CHECK(readsUntilSwitch(orbit) == wordsOfFA0);
}

TEST_CASE("OrbitController merges the Orbit guide's sample character, height 4, width 5, font words 103126B and 100000B, at x 2 and y 100 with INK all ones: once the buffers switch, word 6 of scan-lines 2 to 6 reads 004000B, 003000B, 002400B, 003000B and 004000B, and IACS falls with the second word (Orbit guide 1 figure 1-1, 1.4 Fonts, 1.1 merge rule)") {
  const unsigned short minusHeight4   = 007774;
  const unsigned short x2y100         = 020144;
  const unsigned short dbc0Width5     = 000004;
  const unsigned short firstFontWord  = 0103126;
  const unsigned short secondFontWord = 0100000;
  const int            word6          = 6;
  const int            firstX         = 2;
  const unsigned short expected[]     = {004000, 003000, 002400, 003000, 004000};
  const int            columns        = 5;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  inkAllOnes(orbit);
  orbit.height(minusHeight4);
  orbit.xy(x2y100);
  orbit.dbcWidthSet(dbc0Width5);
  orbit.fontData(firstFontWord);
  CHECK(orbit.iacs());
  orbit.fontData(secondFontWord);
  CHECK_FALSE(orbit.iacs());
  std::vector<unsigned short> band = nextBand(orbit);
  for (int column = 0; column < columns; column++) {
    CHECK(band[bandWord(firstX + column, word6)] == expected[column]);
    band[bandWord(firstX + column, word6)] = 0;
  }
  CHECK(band == std::vector<unsigned short>(band.size(), 0));
  const std::vector<unsigned short> readAgain = nextBand(orbit);
  CHECK(readAgain == std::vector<unsigned short>(readAgain.size(), 0));
}

TEST_CASE("OrbitController sets each band bit whose source bit is 1 to INK[x, y mod 16]: a rule merged over a black word 6 of scan-line 0 with INK 125252B leaves 125252B there (Orbit guide 1.1: 'if SOURCEBIT=1 then BAND[x,y] _ INK[x, y mod 16]'; ContrAlto 2 ORs the INK in instead)") {
  const unsigned short minusHeight16 = 007760;
  const unsigned short x0y96         = 000140;
  const unsigned short dbc0Width1    = 000000;
  const unsigned short rule          = 0177777;
  const unsigned short halftone      = 0125252;
  const int            word6         = 6;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  inkAllOnes(orbit);
  orbit.height(minusHeight16);
  orbit.xy(x0y96);
  orbit.dbcWidthSet(dbc0Width1);
  orbit.fontData(rule);
  orbit.ink(halftone);
  orbit.dbcWidthSet(dbc0Width1);
  orbit.fontData(rule);
  CHECK(nextBand(orbit)[bandWord(0, word6)] == halftone);
}

TEST_CASE("OrbitController clips a character at the top of the band: a rule of height 4 at y 4094 sets only bits 4094 and 4095, the last two of word 255 (Orbit guide 1 figure 1-2, y 0 to 4095; ContrAlto 2 merges only y < 4096)") {
  const unsigned short minusHeight4 = 007774;
  const unsigned short x0y4094      = 007776;
  const unsigned short dbc0Width1   = 000000;
  const unsigned short rule         = 0177777;
  const int            word255      = 0377;
  const unsigned short lastTwoBits  = 000003;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  inkAllOnes(orbit);
  orbit.height(minusHeight4);
  orbit.xy(x0y4094);
  orbit.dbcWidthSet(dbc0Width1);
  orbit.fontData(rule);
  std::vector<unsigned short> band = nextBand(orbit);
  CHECK(band[bandWord(0, word255)] == lastTwoBits);
  band[bandWord(0, word255)] = 0;
  CHECK(band == std::vector<unsigned short>(band.size(), 0));
}

TEST_CASE("OrbitController drops IACS when x would count up from 15 to 16, though width is left: a character of width 20 at x 14 takes scan-lines 14 and 15 only (Orbit guide 1.1 case 3b, 1.5 OrbitFontData)") {
  const unsigned short minusHeight1 = 007777;
  const unsigned short x14y0        = 0160000;
  const unsigned short dbc0Width20  = 000023;
  const unsigned short fontWord     = 0170000;
  const unsigned short bit0         = 0100000;
  const int            x14          = 14;
  const int            x15          = 15;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  inkAllOnes(orbit);
  orbit.height(minusHeight1);
  orbit.xy(x14y0);
  orbit.dbcWidthSet(dbc0Width20);
  orbit.fontData(fontWord);
  CHECK_FALSE(orbit.iacs());
  std::vector<unsigned short> band = nextBand(orbit);
  CHECK(band[bandWord(x14, 0)] == bit0);
  CHECK(band[bandWord(x15, 0)] == bit0);
  band[bandWord(x14, 0)] = 0;
  band[bandWord(x15, 0)] = 0;
  CHECK(band == std::vector<unsigned short>(band.size(), 0));
}

TEST_CASE("OrbitController's ROB holds the last word of the previous buffer after a switch, x 15 and y 4080 to 4095, so the first word read after the switch is that one (Orbit guide 1.8)") {
  const unsigned short minusHeight1 = 007777;
  const unsigned short x15y4095     = 0177777;
  const unsigned short dbc0Width1   = 000000;
  const unsigned short sourceBit    = 0100000;
  const unsigned short bit15        = 000001;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  inkAllOnes(orbit);
  orbit.height(minusHeight1);
  orbit.xy(x15y4095);
  orbit.dbcWidthSet(dbc0Width1);
  orbit.fontData(sourceBit);
  readsUntilSwitch(orbit);
  readsUntilSwitch(orbit);
  CHECK(orbit.outputData() == bit15);
}

TEST_CASE("OrbitController's OrbitDeltaWC counts the full font words used, (Height*SL+DBC)/16: 1 for height 1, width 1 and DBC 15, where ContrAlto 2 counts only the bits merged and answers 0; OrbitDBCWidthRead then reads DBC 0 and width-1 7777B, the width run out (Orbit guide 1.5 OrbitDeltaWC and OrbitDBCWidthRead)") {
  const unsigned short minusHeight1 = 007777;
  const unsigned short x0y0         = 000000;
  const unsigned short dbc15Width1  = 0170000;
  const unsigned short lastBit      = 000001;
  const unsigned short oneWord      = 1;
  const unsigned short widthRunOut  = 0007777;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.xy(x0y0);
  orbit.height(minusHeight1);
  orbit.dbcWidthSet(dbc15Width1);
  orbit.fontData(lastBit);
  CHECK_FALSE(orbit.iacs());
  CHECK(orbit.deltaWC() == oneWord);
  CHECK(orbit.dbcWidthRead() == widthRunOut);
}

TEST_CASE("OrbitController's OrbitDeltaWC and OrbitDBCWidthRead for OrbitTest test 12 parameter set 3 on its second step, x 1, y 7757B, height 15, width 16, font words 1: DWC 16B, DBC 1 and width-1 0 when IACS falls at x 15 (orbittest.parameters set 12.3; ContrAlto 2 oracle screen at 780000000)") {
  const unsigned short minusHeight15 = 007761;
  const unsigned short x1y7757       = 017757;
  const unsigned short dbc0Width16   = 000017;
  const unsigned short fontWord      = 000001;
  const unsigned short dwc16         = 016;
  const unsigned short dbc1Width0    = 010000;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.xy(x1y7757);
  orbit.height(minusHeight15);
  orbit.dbcWidthSet(dbc0Width16);
  while (orbit.iacs()) {
    orbit.fontData(fontWord);
  }
  CHECK(orbit.deltaWC() == dwc16);
  CHECK(orbit.dbcWidthRead() == dbc1Width0);
}

TEST_CASE("OrbitController's OrbitDBCWidthRead reads back what OrbitDBCWidthSet set, DBC 17B and width-1 7777B, with IACS on (OrbitTest doc, test 9; orbittest.parameters set 9.2)") {
  const unsigned short dbc17Width7777 = 0177777;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.control(RESET);
  orbit.dbcWidthSet(dbc17Width7777);
  CHECK(orbit.iacs());
  CHECK(orbit.dbcWidthRead() == dbc17Width7777);
}

TEST_CASE("OrbitController's OrbitDeltaWC reads 0 after a RESET (OrbitTest doc, test 10)") {
  const unsigned short minusHeight16 = 007760;
  const unsigned short dbc0Width16   = 000017;
  const unsigned short rule          = 0177777;
  const unsigned short noWords       = 0;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.height(minusHeight16);
  orbit.dbcWidthSet(dbc0Width16);
  orbit.fontData(rule);
  orbit.fontData(rule);
  orbit.control(RESET);
  CHECK(orbit.deltaWC() == noWords);
}

TEST_CASE("OrbitController sends its ROS commands to, and reads the status of, a ROS cable connected in place of the adapter it was built with, as OrbitTest's jumper connector plugged into the adapter cable loops commands back (OrbitTest doc \"Adapter cable\", tests 2 and 3; Orbit guide 1.5 WHICH)") {
  const unsigned short command          = 012345;
  const int            commandNibble    = 0;
  const int            complementNibble = 4;
  const int            topNibbleShift   = 12;
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  NoROSAdapter         adapter;
  JumperedROSCable     jumpered;
  OrbitController      orbit(&scheduler, &wakeups, &adapter);
  orbit.connectROS(&jumpered);
  orbit.rosCommand(command);
  orbit.control(commandNibble << AUX_SHIFT);
  CHECK((orbit.status() & NIBBLE) == command >> topNibbleShift);
  orbit.control(complementNibble << AUX_SHIFT);
  CHECK((orbit.status() & NIBBLE) == ((~command >> topNibbleShift) & NIBBLE));
}

class OrbitRig {
public:
  Scheduler       scheduler;
  PriorityEncoder wakeups;
  NoROSAdapter    ros;
  OrbitController orbit;

  OrbitRig() :
  scheduler(),
  wakeups(),
  ros(),
  orbit(&scheduler, &wakeups, &ros)
  {
    orbit.registerEvents();
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer);
    wakeups.saveTo(writer);
    orbit.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader);
    wakeups.restoreFrom(reader);
    orbit.restoreFrom(reader);
  }
};

TEST_CASE("OrbitController restored from a snapshot with its Scheduler and wakeups runs on as the one saved: RUN, GOAWAY, FA 370B, band buffer B the image buffer, INK, the Orbit guide's sample character half merged with IACS on, the output read part way through a scan-line, and the refresh timer waiting, which raises REFRESH in the same cycle though the restored board was never reset (Orbit guide 1.1, 1.5, 1.8, 1.9)") {
  const int            fa370          = 0370;
  const unsigned short minusHeight4   = 007774;
  const unsigned short x2y100         = 020144;
  const unsigned short dbc0Width5     = 000004;
  const unsigned short firstFontWord  = 0103126;
  const unsigned short secondFontWord = 0100000;
  const int            wordsRead      = 3;
  const long long      savedCycles    = 5000;
  const long long      firstRefresh   = 11765;
  OrbitRig             saved;
  OrbitRig             restored;
  saved.orbit.reset();
  saved.orbit.control(RESET);
  saved.orbit.startf(PRINTERS);
  saved.orbit.control(auxControl(fa370) | WHICH);
  readsUntilSwitch(saved.orbit);
  inkAllOnes(saved.orbit);
  saved.orbit.height(minusHeight4);
  saved.orbit.xy(x2y100);
  saved.orbit.dbcWidthSet(dbc0Width5);
  saved.orbit.fontData(firstFontWord);
  for (int word = 0; word < wordsRead; word++) {
    saved.orbit.outputData();
  }
  saved.orbit.control(GOAWAY);
  run(saved.scheduler, savedCycles);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(restored.orbit.status() == saved.orbit.status());
  CHECK(restored.orbit.iacs());
  CHECK(restored.orbit.deltaWC() == saved.orbit.deltaWC());
  CHECK(restored.orbit.dbcWidthRead() == saved.orbit.dbcWidthRead());
  CHECK(restored.orbit.fa() == fa370);
  CHECK_FALSE(restored.wakeups.hasWakeup(Task::ORBIT));
  saved.orbit.fontData(secondFontWord);
  restored.orbit.fontData(secondFontWord);
  CHECK(restored.orbit.dbcWidthRead() == saved.orbit.dbcWidthRead());
  CHECK(nextBand(restored.orbit) == nextBand(saved.orbit));
  CHECK(nextBand(restored.orbit) == nextBand(saved.orbit));
  for (long long cycle = savedCycles; cycle < firstRefresh; cycle++) {
    saved.scheduler.cycle();
    restored.scheduler.cycle();
    REQUIRE(restored.orbit.refresh() == saved.orbit.refresh());
  }
  CHECK(restored.orbit.refresh());
  CHECK(restored.wakeups.hasWakeup(Task::ORBIT));
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("OrbitController restored from a snapshot between OrbitDBCWidthSet and the first font word starts that word at DBC, as DBC and the count of bits merged tell the bit under way: the snapshot has no flag for the first word (Orbit guide 1.4 Fonts)") {
  const unsigned short minusHeight4 = 007774;
  const unsigned short x2y100       = 020144;
  const unsigned short dbc5Width5   = 050004;
  const unsigned short word5On      = 03777;
  OrbitRig             saved;
  OrbitRig             restored;
  saved.orbit.control(RESET);
  inkAllOnes(saved.orbit);
  saved.orbit.height(minusHeight4);
  saved.orbit.xy(x2y100);
  saved.orbit.dbcWidthSet(dbc5Width5);
  SnapshotCopy::copy(saved, &restored);
  CHECK_THROWS_AS(SnapshotEntries::savedBy(saved.orbit).at("firstFontWord"), std::logic_error);
  saved.orbit.fontData(word5On);
  restored.orbit.fontData(word5On);
  CHECK(restored.orbit.deltaWC() == 1);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(nextBand(restored.orbit) == nextBand(saved.orbit));
}
