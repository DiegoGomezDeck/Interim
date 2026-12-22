#include "doctest.h"

#include "dover/ContrAltoScanLineTiming.hpp"
#include "dover/DoverEngine.hpp"
#include "dover/TTLROSAdapter.hpp"
#include "fakes/EIPFake.hpp"
#include "fakes/PageSinkSpy.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "timing/Scheduler.hpp"


static const unsigned short TWELVE_BITS     = 07777;
static const long long      SCAN_LINE_CYCLES = 1681;

static void nextScanLine(Scheduler& scheduler) {
  for (long long cycle = 0; cycle < SCAN_LINE_CYCLES; cycle++) {
    scheduler.cycle();
  }
}

TEST_CASE("TTLROSAdapter keeps BitClock (command 2) in bits 4-15 of status word 2 and MotorSpeed (command 3) in word 3, and echoes the last command in word 1: 3002 and 1707, a Dover at 350 bpi (Orbit guide 2.3, 2.4 and 3.1)") {
  const unsigned short    setBitClock   = 025672;
  const unsigned short    setMotorSpeed = 033253;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(setBitClock);
  adapter.command(setMotorSpeed);
  CHECK((adapter.statusWord(2) & TWELVE_BITS) == 3002);
  CHECK((adapter.statusWord(3) & TWELVE_BITS) == 1707);
  CHECK(adapter.statusWord(1) == setMotorSpeed);
}

TEST_CASE("TTLROSAdapter's set scales, command 1, shows BitScale (command bits 4-6) in bits 1-3 of status word 2, MotorScale (7-9) in bits 1-3 of word 3, ExtendVideo (10) and TestPageSync' (12) in bits 2 and 3 of word 4, and CommandLocal (13), CommandBeamOn (14) and TestMode (15) in bits 1 to 3 of word 5 (Orbit guide 2.3, 2.4)") {
  const unsigned short    setScales     = 010000;
  const unsigned short    bitScale5     = 05000;
  const unsigned short    motorScale3   = 0300;
  const unsigned short    extendVideo   = 040;
  const unsigned short    testPageSync  = 010;
  const unsigned short    commandLocal  = 04;
  const unsigned short    commandBeamOn = 02;
  const unsigned short    testMode      = 01;
  const unsigned short    bits1To3      = 070000;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(setScales | bitScale5 | motorScale3 | extendVideo | testPageSync | commandBeamOn);
  CHECK((adapter.statusWord(2) & bits1To3) == 050000);
  CHECK((adapter.statusWord(3) & bits1To3) == 030000);
  CHECK((adapter.statusWord(4) & bits1To3) == 030000);
  CHECK((adapter.statusWord(5) & bits1To3) == 020000);
  adapter.command(setScales | commandLocal | testMode);
  CHECK((adapter.statusWord(2) & bits1To3) == 0);
  CHECK((adapter.statusWord(3) & bits1To3) == 0);
  CHECK((adapter.statusWord(4) & bits1To3) == 0);
  CHECK((adapter.statusWord(5) & bits1To3) == 050000);
}

TEST_CASE("TTLROSAdapter keeps LineSyncDelay (command 4), PageSyncDelay (command 5) and VideoGate (command 7) in bits 4-15 of status words 4, 5 and 7: 4046, 3971 and 3352, a Dover at 350 bpi (Orbit guide 2.3, 2.4 and 3.1)") {
  const unsigned short    setLineSyncDelay = 047716;
  const unsigned short    setPageSyncDelay = 057603;
  const unsigned short    setVideoGate     = 076430;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(setLineSyncDelay);
  adapter.command(setPageSyncDelay);
  adapter.command(setVideoGate);
  CHECK((adapter.statusWord(4) & TWELVE_BITS) == 4046);
  CHECK((adapter.statusWord(5) & TWELVE_BITS) == 3971);
  CHECK((adapter.statusWord(7) & TWELVE_BITS) == 3352);
}

TEST_CASE("TTLROSAdapter's buffer reset, command 0, sets PacketsOK, bit 3 of status word 6 (Orbit guide 2.3, 2.5: 'The PacketsOK condition is set by the Buffer reset command')") {
  const unsigned short    bufferReset = 0;
  const unsigned short    packetsOK   = 010000;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  CHECK((adapter.statusWord(6) & packetsOK) == 0);
  adapter.command(bufferReset);
  CHECK((adapter.statusWord(6) & packetsOK) == packetsOK);
}

TEST_CASE("TTLROSAdapter's SendVideo, bit 0 of status word 0, comes on 4*(4096-PageSyncDelay) scan-lines after PageSync and stays on 4*(4096-VideoGate) scan-lines, a Dover I's 4, and never before the first PageSync, CS-5(0) (Orbit guide 2.1, 2.2: 'i is 1 for Dover II adapters, 4 for older ones'; ContrAlto 2 DoverROS has it on before CS-5(0))") {
  const unsigned short    setPageSyncDelay = 057777;
  const unsigned short    setVideoGate     = 077776;
  const unsigned short    sendVideo        = 0100000;
  const int               beforeCS5        = 375;
  const int               start            = 4;
  const int               gate             = 8;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(setPageSyncDelay);
  adapter.command(setVideoGate);
  adapter.command(060001);
  adapter.command(060000);
  for (int line = 1; line < beforeCS5; line++) {
    nextScanLine(scheduler);
    CHECK((adapter.statusWord(0) & sendVideo) == 0);
  }
  for (int line = 0; line < start + gate + 2; line++) {
    nextScanLine(scheduler);
    CHECK((adapter.statusWord(0) & sendVideo) == (line >= start && line < start + gate ? sendVideo : 0));
  }
}

TEST_CASE("TTLROSAdapter keeps SendVideo on its 4*(4096-VideoGate) scan-lines past the next PageSync, as the Dover's image frame starts about 250 ms after CS-5(n) and lasts about 850 ms of a 1000 ms cycle, and Spruce's gate of 3368 scan-lines from 188 ends after CS-5(n+1) (Orbit guide 2.2, 3.2 and figure 3-1)") {
  const unsigned short    setPageSyncDelay = 056226;
  const unsigned short    setVideoGate     = 077776;
  const unsigned short    sendVideo        = 0100000;
  const int               beforeCS5        = 375;
  const int               cycleScanLines   = 3500;
  const int               start            = 3496;
  const int               gate             = 8;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(setPageSyncDelay);
  adapter.command(setVideoGate);
  adapter.command(060001);
  adapter.command(060000);
  for (int line = 1; line < beforeCS5; line++) {
    nextScanLine(scheduler);
  }
  for (int line = 0; line < cycleScanLines + gate; line++) {
    nextScanLine(scheduler);
    CHECK((adapter.statusWord(0) & sendVideo) == (line >= start && line < start + gate ? sendVideo : 0));
  }
}

TEST_CASE("TTLROSAdapter counts the ROS's scan-lines in LineCount, bits 0-3 of status word 7, one every 285714 ns with ContrAltoScanLineTiming, PrintMode on or off, so that Spruce's ROSCheck sees the polygon scanning (Orbit guide 2.4; SprucePrinDover.bcpl ROSCheck: 'the low four bits of the line count ... are changing'; ContrAlto 2 DoverROS counts a read of word 7 instead)") {
  const unsigned short    lineCount = 0170000;
  const int               lines     = 17;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  for (int line = 0; line < lines; line++) {
    CHECK((adapter.statusWord(7) & lineCount) == (line % 16) << 12);
    nextScanLine(scheduler);
  }
}

class DoverRig {
public:
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  EIPFake                 eip;
  PageSinkSpy             sink;
  TTLROSAdapter           adapter;

  DoverRig() :
  scheduler(),
  timing(),
  engine(),
  eip(),
  sink(),
  adapter(&engine, &scheduler, &timing)
  {
    adapter.reset();
    adapter.connect(&eip);
    engine.connect(&sink);
    adapter.registerEvents();
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer);
    writer->openSection("Dover");
    engine.saveTo(writer);
    writer->closeSection();
    writer->openSection("ROS adapter");
    adapter.saveTo(writer);
    writer->closeSection();
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader);
    reader->openSection("Dover");
    engine.restoreFrom(reader);
    reader->closeSection();
    reader->openSection("ROS adapter");
    adapter.restoreFrom(reader);
    reader->closeSection();
  }

  bool showsTheSameStatus(const DoverRig& other) const {
    const int words = 10;
    for (int word = 0; word < words; word++) {
      if (adapter.statusWord(word) != other.adapter.statusWord(word)) {
        return false;
      }
    }
    return true;
  }
};

static void printRequest(TTLROSAdapter& adapter) {
  adapter.command(060001);
  adapter.command(060000);
}

TEST_CASE("TTLROSAdapter restored from a snapshot with its Scheduler and DoverEngine runs on as the one saved: the scales, BitClock, MotorSpeed, LineSyncDelay, PageSyncDelay and VideoGate set, the last command, SendVideo on 100 scan-lines into Spruce's window of sheet 1, BufferUnderflow and the last data word it repeats with SLOTTAKE off, and the line sync waiting half way through a scan-line: it shows the same status words on every scan-line and prints the same sheet (Orbit guide 2.1 to 2.5)") {
  const unsigned short setScales        = 010777;
  const unsigned short setBitClock      = 025635;
  const unsigned short setMotorSpeed    = 033253;
  const unsigned short setLineSync      = 047716;
  const unsigned short setPageSyncDelay = 057721;
  const unsigned short setVideoGate     = 076266;
  const int            beforeCS5        = 375;
  const int            cycleScanLines   = 3500;
  const int            videoStart       = 188;
  const int            intoVideo        = 100;
  const long long      halfScanLine     = 840;
  const int            sheetScanLines   = 2 * cycleScanLines;
  DoverRig             saved;
  DoverRig             restored;
  saved.adapter.command(setScales);
  saved.adapter.command(setBitClock);
  saved.adapter.command(setMotorSpeed);
  saved.adapter.command(setLineSync);
  saved.adapter.command(setPageSyncDelay);
  saved.adapter.command(setVideoGate);
  printRequest(saved.adapter);
  for (int line = 1; line < beforeCS5; line++) {
    nextScanLine(saved.scheduler);
  }
  printRequest(saved.adapter);
  for (int line = 0; line < cycleScanLines + videoStart + intoVideo; line++) {
    nextScanLine(saved.scheduler);
  }
  saved.eip.setSlotTake(false);
  restored.eip.setSlotTake(false);
  nextScanLine(saved.scheduler);
  for (long long cycle = 0; cycle < halfScanLine; cycle++) {
    saved.scheduler.cycle();
  }
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(restored.showsTheSameStatus(saved));
  for (int line = 0; line < sheetScanLines && saved.sink.pages() == 0; line++) {
    nextScanLine(saved.scheduler);
    nextScanLine(restored.scheduler);
    REQUIRE(restored.showsTheSameStatus(saved));
  }
  REQUIRE(saved.sink.pages() == 1);
  REQUIRE(restored.sink.pages() == 1);
  int differentWords = 0;
  for (int scanLine = 0; scanLine < PrintedPage::SCANLINES; scanLine++) {
    for (int word = 0; word < PrintedPage::SCANLINE_WORDS; word++) {
      if (restored.sink.word(0, scanLine, word) != saved.sink.word(0, scanLine, word)) {
        differentWords++;
      }
    }
  }
  CHECK(differentWords == 0);
  CHECK(restored.sink.word(0, 3000, 17) != 0);
  CHECK(restored.sink.bitsPerInch(0) == saved.sink.bitsPerInch(0));
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}
