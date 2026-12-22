#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "dover/ContrAltoScanLineTiming.hpp"
#include "dover/TTLROSAdapter.hpp"
#include "fakes/EIPFake.hpp"
#include "fakes/PrintingEngineFake.hpp"
#include "orbit/OrbitController.hpp"
#include "timing/Scheduler.hpp"


static const unsigned short RESET                   = 1;
static const unsigned short ESS_AND_SLOTTAKE        = 0300;
static const unsigned short PAGE_SYNC_DELAY_4_LINES = 057777;
static const unsigned short NO_VIDEO_GATE           = 070000;
static const unsigned short PRINT_REQUEST           = 060001;
static const long long      SCAN_LINE_CYCLES        = 1681;

static void scanLines(Scheduler& scheduler, int scanLines) {
  for (long long cycle = 0; cycle < SCAN_LINE_CYCLES * scanLines; cycle++) {
    scheduler.cycle();
  }
}

static void mergeSampleCharacter(OrbitController& orbit) {
  const int            scanLines = 16;
  const int            xShift    = 12;
  const unsigned short allOnes   = 0177777;
  for (int x = 0; x < scanLines; x++) {
    orbit.xy((unsigned short) (x << xShift));
    orbit.ink(allOnes);
  }
  orbit.height(007774);
  orbit.xy(020144);
  orbit.dbcWidthSet(000004);
  orbit.fontData(0103126);
  orbit.fontData(0100000);
}

TEST_CASE("TTLROSAdapter takes 256-FA words per scan-line from the Orbit's output while SendVideo is on and SLOTTAKE is set, into that scan-line of the PrintedPage, at its place along the scan-line: the Orbit guide's sample character, merged at x 2 to 6 and word 6 of the second band read, prints on scan-lines 18 to 22, word 7, one word later through the ROB (Orbit guide 1.8, 2.1; ContrAlto 2 DoverROS)") {
  const unsigned short    expected[] = {004000, 003000, 002400, 003000, 004000};
  const int               columns    = 5;
  const int               firstLine  = 18;
  const int               word7      = 7;
  Scheduler               scheduler;
  PriorityEncoder         wakeups;
  ContrAltoScanLineTiming timing;
  PrintingEngineFake      engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  OrbitController         orbit(&scheduler, &wakeups, &adapter);
  adapter.reset();
  adapter.connect(orbit.eip());
  orbit.reset();
  orbit.control(RESET);
  mergeSampleCharacter(orbit);
  orbit.control(ESS_AND_SLOTTAKE);
  adapter.command(PAGE_SYNC_DELAY_4_LINES);
  adapter.command(NO_VIDEO_GATE);
  adapter.command(PRINT_REQUEST);
  scanLines(scheduler, 4 + 32);
  for (int column = 0; column < columns; column++) {
    CHECK(engine.page().word(firstLine + column, word7) == expected[column]);
  }
  CHECK(engine.page().word(firstLine - 1, word7) == 0);
  CHECK(engine.page().word(firstLine, word7 - 1) == 0);
}

TEST_CASE("TTLROSAdapter with SLOTTAKE off repeats the last data word over the scan-line and sets BufferUnderflow, bit 2 of status word 6, which buffer reset clears (Orbit guide 2.1: 'the adapter will simply repeat the last data it received until SendVideo goes false', 2.5; ContrAlto 2 DoverROS leaves the scan-line white)") {
  const unsigned short    bufferUnderflow = 020000;
  const unsigned short    bufferReset     = 0;
  const unsigned short    lastData        = 0400;
  const int               words           = 256;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  PrintingEngineFake      engine;
  EIPFake                 eip;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.connect(&eip);
  adapter.command(PAGE_SYNC_DELAY_4_LINES);
  adapter.command(NO_VIDEO_GATE);
  adapter.command(PRINT_REQUEST);
  scanLines(scheduler, 5);
  CHECK((adapter.statusWord(6) & bufferUnderflow) == 0);
  eip.setSlotTake(false);
  scanLines(scheduler, 1);
  for (int word = 0; word < words; word++) {
    CHECK(engine.page().word(1, word) == lastData);
  }
  CHECK((adapter.statusWord(6) & bufferUnderflow) == bufferUnderflow);
  adapter.command(bufferReset);
  CHECK((adapter.statusWord(6) & bufferUnderflow) == 0);
}

TEST_CASE("TTLROSAdapter takes 256-FA words a scan-line, 10B with FA 370B, and places them at words FA to 255 of the scan-line, the y the Orbit gives them (Orbit guide 1.2, 2.1)") {
  const int               fa    = 0370;
  const int               words = 256;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  PrintingEngineFake      engine;
  EIPFake                 eip;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.connect(&eip);
  eip.setFA(fa);
  adapter.command(PAGE_SYNC_DELAY_4_LINES);
  adapter.command(NO_VIDEO_GATE);
  adapter.command(PRINT_REQUEST);
  scanLines(scheduler, 6);
  for (int word = 0; word < fa; word++) {
    CHECK(engine.page().word(0, word) == 0);
  }
  for (int word = fa; word < words; word++) {
    CHECK(engine.page().word(0, word) == word - fa + 1);
    CHECK(engine.page().word(1, word) == words - fa + word - fa + 1);
  }
}
