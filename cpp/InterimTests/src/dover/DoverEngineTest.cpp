#include "doctest.h"

#include "dover/ContrAltoScanLineTiming.hpp"
#include "dover/DoverEngine.hpp"
#include "dover/PrintedPage.hpp"
#include "dover/TTLROSAdapter.hpp"
#include "fakes/EIPFake.hpp"
#include "fakes/PageSinkSpy.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"
#include "timing/Scheduler.hpp"


static const int            CYCLE_SCAN_LINES = 3500;
static const int            BEFORE_CS5       = 375;
static const int            COUNT_H_LINE     = 3136;
static const unsigned short COUNT_H          = 010000;

static void printRequest(DoverEngine& engine) {
  engine.externalCommand1(1);
  engine.externalCommand1(0);
}

static void scanLines(DoverEngine& engine, int scanLines) {
  for (int scanLine = 0; scanLine < scanLines; scanLine++) {
    engine.scanLine();
  }
}

static void run(Scheduler& scheduler, long long cycles) {
  for (long long cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

static bool countH(const DoverEngine& engine) {
  return (engine.statusWord(8) & COUNT_H) != 0;
}

TEST_CASE("DoverEngine reports the engine ready as Spruce's ROSCheck wants it, (word 9 & 2100B) = 2000B and (word 8 & 2004B) = 4, with ID 0 and serial 0, a Dover I (SprucePrinDover.bcpl ROSCheck; Orbit guide 2.4, 3.3; ContrAlto 2 DoverROS w8 0x0094, w9 0x0404)") {
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  CHECK((adapter.statusWord(9) & 02100) == 02000);
  CHECK((adapter.statusWord(8) & 02004) == 04);
  CHECK(adapter.statusWord(10) == 0);
  CHECK(adapter.statusWord(11) == 0);
}

TEST_CASE("DoverEngine takes ExternalCommand1 60001B then 60000B, a rising low-order bit, as a PrintRequest that turns PrintMode on, bit 1 of status word 0 (Orbit guide 2.4, 3.2; SprucePrinDover.bcpl FeedASheet)") {
  const unsigned short    externalCommand1 = 060000;
  const unsigned short    printRequest     = 060001;
  const unsigned short    printMode        = 040000;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(externalCommand1);
  CHECK((adapter.statusWord(0) & printMode) == 0);
  adapter.command(printRequest);
  adapter.command(externalCommand1);
  CHECK((adapter.statusWord(0) & printMode) == printMode);
}

TEST_CASE("DoverEngine sends its first PageSync, CS-5(0), 375 scan-lines after the PrintRequest, about 250 ms at ContrAlto 2's 3500 scan-lines a second (Orbit guide 3.2 cold start; ContrAlto 2 DoverROS starts the engine at scan-line -375)") {
  DoverEngine engine;
  engine.externalCommand1(1);
  for (int scanLine = 1; scanLine < BEFORE_CS5; scanLine++) {
    CHECK_FALSE(engine.scanLine());
  }
  CHECK(engine.scanLine());
}

TEST_CASE("DoverEngine raises Count-H, bit 3 of status word 8, from scan-line 3136 of a sheet's cycle, 896 ms after its CS-5, to the next CS-5, and not in the cold-start cycle, which feeds no sheet; a PrintRequest within the cold-start cycle feeds sheet 1 (Orbit guide 3.2, 3.3; ContrAlto 2 DoverROS raises it in the cold-start cycle too)") {
  DoverEngine engine;
  printRequest(engine);
  scanLines(engine, BEFORE_CS5);
  printRequest(engine);
  for (int scanLine = 1; scanLine < CYCLE_SCAN_LINES; scanLine++) {
    engine.scanLine();
    CHECK_FALSE(countH(engine));
  }
  CHECK(engine.scanLine());
  scanLines(engine, COUNT_H_LINE);
  CHECK_FALSE(countH(engine));
  engine.scanLine();
  CHECK(countH(engine));
  scanLines(engine, CYCLE_SCAN_LINES - COUNT_H_LINE - 2);
  CHECK(countH(engine));
  CHECK(engine.scanLine());
  CHECK_FALSE(countH(engine));
}

TEST_CASE("DoverEngine runs out when no PrintRequest comes within a cycle: PrintMode goes off 8 page cycles, 28000 scan-lines, after the last sheet's CS-5, the 7 gratuitous CS-5s and the cycle after the last one, as ContrAlto 2 counts them (Orbit guide 3.2 runout shut-down; ContrAlto 2 DoverROS: 47068000 cycles in the oracle)") {
  const int   runoutCycles = 8;
  DoverEngine engine;
  printRequest(engine);
  scanLines(engine, BEFORE_CS5);
  printRequest(engine);
  scanLines(engine, CYCLE_SCAN_LINES * 2);
  scanLines(engine, CYCLE_SCAN_LINES * runoutCycles - 1);
  CHECK(engine.printMode());
  engine.scanLine();
  CHECK_FALSE(engine.printMode());
}

TEST_CASE("DoverEngine feeds a sheet again when a PrintRequest comes during the runout: the cycle after the next CS-5 raises Count-H, and PrintMode stays on (Orbit guide 3.2: 'the first CS-5 after your PrintRequest will be blessed with a corresponding sheet of paper'; ContrAlto 2 DoverROS feeds it in the current cycle)") {
  const int   runoutCycles = 8;
  DoverEngine engine;
  printRequest(engine);
  scanLines(engine, BEFORE_CS5);
  printRequest(engine);
  scanLines(engine, CYCLE_SCAN_LINES * 2);
  printRequest(engine);
  scanLines(engine, CYCLE_SCAN_LINES - 1);
  CHECK_FALSE(countH(engine));
  scanLines(engine, CYCLE_SCAN_LINES);
  CHECK(countH(engine));
  scanLines(engine, CYCLE_SCAN_LINES * runoutCycles);
  CHECK(engine.printMode());
}

TEST_CASE("DoverEngine runs out after the cold-start cycle when no second PrintRequest comes: PrintMode goes off 9 page cycles after CS-5(0), the cold-start cycle and the 8 of the runout (Orbit guide 3.2: shut-down 'whenever it fails to receive a PrintRequest in time'; ContrAlto 2 DoverROS)") {
  const int   cycles = 9;
  DoverEngine engine;
  printRequest(engine);
  scanLines(engine, BEFORE_CS5);
  scanLines(engine, CYCLE_SCAN_LINES * cycles - 1);
  CHECK(engine.printMode());
  engine.scanLine();
  CHECK_FALSE(engine.printMode());
}

TEST_CASE("DoverEngine ends its first sheet 7375 scan-lines of 1681 microcycles, 12397375, after the PrintRequest: 375 before CS-5(0), the cold-start cycle with no sheet, and the sheet's 3500, its Count-H falling then; ContrAltoScanLineTiming's scan-line is 1/3500 s, 285714 ns, rescheduled from when it fires (Orbit guide 3.2; ContrAlto 2 DoverROS; oracle align.press: 12397374 from the step that sends the PrintRequest)") {
  const long long         firstSheet = 12397375;
  const long long         coldStart  = 375 * 1681;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.command(060001);
  adapter.command(060000);
  run(scheduler, coldStart);
  adapter.command(060001);
  adapter.command(060000);
  run(scheduler, firstSheet - coldStart - 1);
  CHECK(countH(engine));
  scheduler.cycle();
  CHECK_FALSE(countH(engine));
}

TEST_CASE("DoverEngine hands each sheet to its PageSink as a PrintedPage of 3500 scan-lines of 4096 bits when the sheet's cycle ends, and keeps to itself the cold-start cycle, which carries no sheet (Orbit guide 3.2: the cold-start image 'will not be transferred to paper'; ContrAlto 2 DoverROS)") {
  const unsigned short coldStartData = 0123456;
  const unsigned short sheetData     = 004000;
  const int            pageScanLines = PrintedPage::SCANLINES;
  const int            pageBits      = PrintedPage::SCANLINE_WORDS * 16;
  DoverEngine          engine;
  PageSinkSpy          sink;
  engine.connect(&sink);
  CHECK(pageScanLines == 3500);
  CHECK(pageBits == 4096);
  printRequest(engine);
  scanLines(engine, BEFORE_CS5);
  printRequest(engine);
  engine.video(0, 0, coldStartData);
  scanLines(engine, CYCLE_SCAN_LINES);
  CHECK(sink.pages() == 0);
  engine.video(10, 7, sheetData);
  scanLines(engine, CYCLE_SCAN_LINES - 1);
  CHECK(sink.pages() == 0);
  engine.scanLine();
  REQUIRE(sink.pages() == 1);
  CHECK(sink.word(0, 10, 7) == sheetData);
  CHECK(sink.word(0, 0, 0) == 0);
  scanLines(engine, CYCLE_SCAN_LINES * 8);
  CHECK(sink.pages() == 1);
}

TEST_CASE("DoverEngine keeps on a sheet all of its SendVideo window, which runs past the next CS-5: with Spruce's PageSyncDelay 4049 and VideoGate 3254, scan-lines 0 to 3367 of sheet 1 are the 3368 the EIP gives in its own window, and none of the cold-start window's (Orbit guide 2.2, 3.2 and figure 3-1: the image starts about 250 ms after CS-5(n) and lasts about 850 ms)") {
  const unsigned short    pageSyncDelay  = 057721;
  const unsigned short    videoGate      = 076266;
  const int               gateScanLines  = 3368;
  const int               lastWord       = PrintedPage::SCANLINE_WORDS - 1;
  const int               sheetScanLines = BEFORE_CS5 + CYCLE_SCAN_LINES * 2 + 188 + gateScanLines;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  EIPFake                 eip;
  PageSinkSpy             sink;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.connect(&eip);
  engine.connect(&sink);
  adapter.command(pageSyncDelay);
  adapter.command(videoGate);
  adapter.command(060001);
  adapter.command(060000);
  run(scheduler, 1681LL * BEFORE_CS5);
  adapter.command(060001);
  adapter.command(060000);
  run(scheduler, 1681LL * sheetScanLines);
  REQUIRE(sink.pages() == 1);
  const unsigned short first = sink.word(0, 0, 0);
  CHECK(sink.word(0, 3311, lastWord) == (unsigned short) (first + 3312 * 256 - 1));
  CHECK(sink.word(0, 3312, 0) == (unsigned short) (first + 3312 * 256));
  CHECK(sink.word(0, gateScanLines - 1, lastWord) == (unsigned short) (first + gateScanLines * 256 - 1));
}

TEST_CASE("DoverEngine holds no PrintedPage, 3500 scan-lines of 256 words, until a PrintRequest starts it, so that an Alto without the Orbit board, on the web or on iOS too, does not carry 1.8 MB for a sheet it never prints") {
  DoverEngine engine;
  CHECK_FALSE(engine.holdsPage());
  printRequest(engine);
  CHECK(engine.holdsPage());
}

TEST_CASE("DoverEngine with PrintMode off lets scan-lines pass: it starts no cycle and holds no page") {
  DoverEngine engine;
  scanLines(engine, CYCLE_SCAN_LINES);
  CHECK_FALSE(engine.printMode());
  CHECK_FALSE(engine.holdsPage());
}

TEST_CASE("DoverEngine with PrintMode off images no video and holds no page") {
  DoverEngine engine;
  engine.videoOn(2973);
  engine.video(0, 0, 0177777);
  engine.videoOff();
  CHECK_FALSE(engine.holdsPage());
}

TEST_CASE("DoverEngine keeps the sheet's scan-lines and bits per inch when SendVideo stays on past its last one, as PageSyncDelay changed in the middle of the sheet and VideoGate counts 3600 scan-lines (Orbit guide 2.1, 2.4)") {
  const unsigned short    spruceBitClock      = 025635;
  const unsigned short    pageSyncDelay4Lines = 057777;
  const unsigned short    pageSyncDelayNever  = 050000;
  const unsigned short    videoGate3600Lines  = 0100000 - 900;
  Scheduler               scheduler;
  ContrAltoScanLineTiming timing;
  DoverEngine             engine;
  EIPFake                 eip;
  PageSinkSpy             sink;
  TTLROSAdapter           adapter(&engine, &scheduler, &timing);
  adapter.reset();
  adapter.connect(&eip);
  engine.connect(&sink);
  adapter.command(spruceBitClock);
  adapter.command(pageSyncDelay4Lines);
  adapter.command(videoGate3600Lines);
  adapter.command(060001);
  adapter.command(060000);
  run(scheduler, 1681LL * BEFORE_CS5);
  adapter.command(060001);
  adapter.command(060000);
  run(scheduler, 1681LL * (CYCLE_SCAN_LINES + CYCLE_SCAN_LINES / 2));
  adapter.command(pageSyncDelayNever);
  run(scheduler, 1681LL * CYCLE_SCAN_LINES);
  REQUIRE(sink.pages() == 1);
  CHECK(sink.bitsPerInch(0) == 384);
  CHECK(sink.word(0, CYCLE_SCAN_LINES - 1, 0) != 0);
}

TEST_CASE("DoverEngine gives each sheet the bits per inch along the scan-line that the adapter's BitClock makes, B = 4*(4096-BitClock)/h with the Dover's h of 11.7 inches: 384 for Spruce's BitClock 2973 (Orbit guide 2.2 and 3.1)") {
  const int   spruceBitClock = 2973;
  DoverEngine engine;
  PageSinkSpy sink;
  engine.connect(&sink);
  printRequest(engine);
  scanLines(engine, BEFORE_CS5);
  printRequest(engine);
  scanLines(engine, CYCLE_SCAN_LINES);
  engine.videoOn(spruceBitClock);
  engine.videoOff();
  scanLines(engine, CYCLE_SCAN_LINES);
  REQUIRE(sink.pages() == 1);
  CHECK(sink.bitsPerInch(0) == 384);
}

TEST_CASE("DoverEngine restored from a snapshot runs on as the one saved: in the cycle of sheet 1 with Count-H up, sheet 2 requested and SendVideo on, it ends sheet 1 when SendVideo goes off past the next CS-5 and hands its PageSink the PrintedPage being imaged, its words and bits per inch, feeds sheet 2 and runs out in the same scan-line (Orbit guide 2.2, 3.2, 3.3)") {
  const int            spruceBitClock = 2973;
  const int            bitsPerInch    = 384;
  const unsigned short savedData      = 0123456;
  const unsigned short laterData      = 0154321;
  const int            runoutCycles   = 8;
  DoverEngine          saved;
  DoverEngine          restored;
  PageSinkSpy          savedSink;
  PageSinkSpy          restoredSink;
  saved.connect(&savedSink);
  restored.connect(&restoredSink);
  printRequest(saved);
  scanLines(saved, BEFORE_CS5);
  printRequest(saved);
  scanLines(saved, CYCLE_SCAN_LINES);
  saved.videoOn(spruceBitClock);
  saved.video(10, 7, savedData);
  scanLines(saved, COUNT_H_LINE + 1);
  printRequest(saved);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(restored.holdsPage());
  CHECK(restored.printMode());
  CHECK(countH(restored));
  scanLines(saved, CYCLE_SCAN_LINES - COUNT_H_LINE - 1);
  scanLines(restored, CYCLE_SCAN_LINES - COUNT_H_LINE - 1);
  CHECK_FALSE(countH(restored));
  CHECK(restoredSink.pages() == 0);
  saved.video(3400, 9, laterData);
  restored.video(3400, 9, laterData);
  saved.videoOff();
  restored.videoOff();
  REQUIRE(restoredSink.pages() == 1);
  CHECK(restoredSink.word(0, 10, 7) == savedData);
  CHECK(restoredSink.word(0, 3400, 9) == laterData);
  CHECK(restoredSink.bitsPerInch(0) == bitsPerInch);
  for (int scanLine = 0; scanLine < CYCLE_SCAN_LINES * (runoutCycles + 2); scanLine++) {
    saved.scanLine();
    restored.scanLine();
    REQUIRE(restored.printMode() == saved.printMode());
    REQUIRE(countH(restored) == countH(saved));
  }
  CHECK_FALSE(restored.printMode());
  CHECK(restoredSink.pages() == savedSink.pages());
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("DoverEngine restored from a snapshot of an engine that never printed holds no PrintedPage, though it held one before, and starts a sheet on the next PrintRequest as the one saved (Orbit guide 3.2)") {
  DoverEngine saved;
  DoverEngine restored;
  printRequest(restored);
  scanLines(restored, BEFORE_CS5);
  REQUIRE(restored.holdsPage());
  SnapshotCopy::copy(saved, &restored);
  CHECK_FALSE(restored.holdsPage());
  CHECK_FALSE(restored.printMode());
  printRequest(restored);
  CHECK(restored.holdsPage());
  CHECK(restored.printMode());
}

TEST_CASE("DoverEngine refuses to be restored to a state it does not have, as the snapshot is damaged: it has 4, from 0 to 3") {
  DoverEngine     engine;
  SnapshotEntries saved = SnapshotEntries::savedBy(engine);
  saved.at("state")     = SnapshotEntries::number(3);
  CHECK_NOTHROW(saved.restore(&engine));
  saved.at("state") = SnapshotEntries::number(4);
  CHECK_THROWS_WITH_AS(saved.restore(&engine), "the snapshot has no state 4 of a DoverEngine", std::logic_error);
}
