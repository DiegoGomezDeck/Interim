#include "doctest.h"

#include "fakes/HardwareNoiseSinkSpy.hpp"
#include "fakes/InkedSheets.hpp"
#include "hytype/HyTypePrinter.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"

#include <cmath>
#include <memory>
#include <vector>


static const int PAPER_STROBE    = 0100000;
static const int RESTORE         = 0040000;
static const int RIBBON_UP       = 0020000;
static const int DAISY_STROBE    = 0010000;
static const int CARRIAGE_STROBE = 0004000;
static const int NEGATIVE        = 0002000;

static const int READY_WITHOUT_CHECK = 0061777;

static const int INCH_OF_CARRIAGE = 60;
static const int INCH_OF_PAPER    = 48;
static const int SHEET            = 11 * INCH_OF_PAPER;
static const int DOTS_PER_INCH    = 350;
static const int CELL_WIDTH       = 35;
static const int CELL_HEIGHT      = 58;
static const int FIRST_CELL       = 431;

static const long long SECOND = AltoTiming::CYCLES_PER_SECOND;

static void latch(HyTypePrinter* printer, int word) {
  printer->outputLatched(0, (unsigned short) word);
}

static void toggle(HyTypePrinter* printer, int argument, int strobe) {
  latch(printer, argument);
  latch(printer, argument | strobe);
  latch(printer, argument);
}

static void moveCarriage(HyTypePrinter* printer, int displacement) {
  toggle(printer, displacement < 0 ? NEGATIVE - displacement : displacement, CARRIAGE_STROBE);
}

static void feedPaper(HyTypePrinter* printer, int displacement) {
  toggle(printer, displacement < 0 ? NEGATIVE - displacement : displacement, PAPER_STROBE);
}

static void print(HyTypePrinter* printer, int character) {
  toggle(printer, RIBBON_UP | character, DAISY_STROBE);
}

static bool isOnlyInkOf(const InkedSheets& sheets, int sheet, int top, int left) {
  return sheets.ink(sheet) > 0 && sheets.inkIn(sheet, top, left, CELL_HEIGHT, CELL_WIDTH) == sheets.ink(sheet);
}

static int inkOf(int character, int strikes) {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  moveCarriage(&printer, 3 * INCH_OF_CARRIAGE);
  for (int strike = 0; strike < strikes; strike++) {
    print(&printer, character);
  }
  feedPaper(&printer, SHEET);
  return sheets.ink(0);
}

TEST_CASE("HyTypePrinter is ready at rest, with no check, and leaves the lines of the mouse, the keyset and the memory switch alone (manual 5.4.1)") {
  HyTypePrinter printer;
  CHECK(printer.inputLines(0) == READY_WITHOUT_CHECK);
}

TEST_CASE("HyTypePrinter pulls up the ready line of what it is doing, and only that one, until it is done (manual 5.4.1)") {
  HyTypePrinter wheel;
  HyTypePrinter carriage;
  HyTypePrinter paper;
  print(&wheel, 'A');
  moveCarriage(&carriage, INCH_OF_CARRIAGE);
  feedPaper(&paper, INCH_OF_PAPER);
  CHECK(wheel.inputLines(1) == (READY_WITHOUT_CHECK | DAISY_STROBE));
  CHECK(carriage.inputLines(1) == (READY_WITHOUT_CHECK | CARRIAGE_STROBE));
  CHECK(paper.inputLines(1) == (READY_WITHOUT_CHECK | PAPER_STROBE));
  for (const HyTypePrinter* printer : { &wheel, &carriage, &paper }) {
    CHECK(printer->inputLines(SECOND) == READY_WITHOUT_CHECK);
  }
}

TEST_CASE("HyTypePrinter pulls up its three ready lines while it is restored") {
  HyTypePrinter printer;
  toggle(&printer, 0, RESTORE);
  CHECK(printer.inputLines(3 * SECOND) == (READY_WITHOUT_CHECK | PAPER_STROBE | DAISY_STROBE | CARRIAGE_STROBE));
  CHECK(printer.inputLines(5 * SECOND) == READY_WITHOUT_CHECK);
}

TEST_CASE("HyTypePrinter plugged into another Alto, whose cycles start again, is ready") {
  HyTypePrinter printer;
  toggle(&printer, 0, RESTORE);
  printer.plugged();
  CHECK(printer.inputLines(0) == READY_WITHOUT_CHECK);
}

TEST_CASE("HyTypePrinter sounds when its hammer strikes, not when it is told to") {
  HardwareNoiseSinkSpy noises;
  HyTypePrinter        printer;
  printer.connectNoises(&noises);
  print(&printer, 'A');
  print(&printer, 'A');
  printer.startFrame(SECOND);
  const std::vector<long long> strikes = noises.cyclesOf(HardwareNoise::STRIKE);
  REQUIRE(strikes.size() == 2);
  CHECK(strikes[0] > SECOND / 250);
  CHECK(strikes[1] - strikes[0] == doctest::Approx(0.016 * SECOND).epsilon(0.001));
}

TEST_CASE("HyTypePrinter sounds in the frame in which its hammer strikes, not in the one that asks for it while the carriage still goes back to the margin") {
  HardwareNoiseSinkSpy noises;
  HyTypePrinter        printer;
  printer.connectNoises(&noises);
  moveCarriage(&printer, 8 * INCH_OF_CARRIAGE);
  print(&printer, 'A');
  printer.startFrame(SECOND / 10);
  CHECK(noises.cyclesOf(HardwareNoise::STRIKE).empty());
  printer.startFrame(SECOND / 2);
  printer.startFrame(SECOND);
  CHECK(noises.cyclesOf(HardwareNoise::STRIKE).size() == 1);
}

TEST_CASE("HyTypePrinter prints a character where the carriage and the paper are, and the sheet comes out once 11 inches of paper have gone by: the carriage's first inch is off the sheet and its first line an inch down") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  moveCarriage(&printer, 3 * INCH_OF_CARRIAGE);
  print(&printer, 'H');
  feedPaper(&printer, SHEET - INCH_OF_PAPER - 1);
  CHECK(sheets.count() == 0);
  feedPaper(&printer, 1);
  REQUIRE(sheets.count() == 1);
  CHECK(sheets.bitsPerInch(0) == DOTS_PER_INCH);
  CHECK(isOnlyInkOf(sheets, 0, FIRST_CELL, 2 * DOTS_PER_INCH));
}

TEST_CASE("HyTypePrinter moves the carriage by 1/60 inch and the paper by 1/48 inch, forward or, with UTILOUT[5], back") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  moveCarriage(&printer, 4 * INCH_OF_CARRIAGE);
  moveCarriage(&printer, -INCH_OF_CARRIAGE);
  feedPaper(&printer, 3 * INCH_OF_PAPER);
  feedPaper(&printer, -INCH_OF_PAPER);
  print(&printer, 'H');
  feedPaper(&printer, SHEET);
  REQUIRE(sheets.count() == 1);
  CHECK(isOnlyInkOf(sheets, 0, FIRST_CELL + 2 * DOTS_PER_INCH, 2 * DOTS_PER_INCH));
}

TEST_CASE("HyTypePrinter goes back to its left margin when it is restored") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  moveCarriage(&printer, 5 * INCH_OF_CARRIAGE);
  toggle(&printer, 0, RESTORE);
  moveCarriage(&printer, 2 * INCH_OF_CARRIAGE);
  print(&printer, 'H');
  feedPaper(&printer, SHEET);
  CHECK(isOnlyInkOf(sheets, 0, FIRST_CELL, DOTS_PER_INCH));
}

TEST_CASE("HyTypePrinter strikes each time the strobe goes from 0 to 1, not for each word stored with it at 1") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  latch(&printer, CARRIAGE_STROBE | 2 * INCH_OF_CARRIAGE);
  latch(&printer, CARRIAGE_STROBE | 2 * INCH_OF_CARRIAGE);
  print(&printer, 'H');
  feedPaper(&printer, SHEET);
  CHECK(isOnlyInkOf(sheets, 0, FIRST_CELL, DOTS_PER_INCH));
}

TEST_CASE("HyTypePrinter prints every code below 40B as a lower case w") {
  CHECK(inkOf(037, 1) == inkOf('w', 1));
  CHECK(inkOf(040, 1) == 0);
}

TEST_CASE("HyTypePrinter prints bolder a character struck several times in one place, as Gypsy does with bold") {
  const int bold = inkOf('H', 8);
  CHECK(bold > inkOf('H', 1) * 5 / 4);
  CHECK(bold < inkOf('H', 1) * 3);
}

TEST_CASE("HyTypePrinter leaves no ink with the ribbon down") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  moveCarriage(&printer, 2 * INCH_OF_CARRIAGE);
  toggle(&printer, 'H', DAISY_STROBE);
  feedPaper(&printer, SHEET);
  REQUIRE(sheets.count() == 1);
  CHECK(sheets.ink(0) == 0);
}

TEST_CASE("HyTypePrinter prints nothing off the sides of the sheet") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  print(&printer, 'H');
  moveCarriage(&printer, 12 * INCH_OF_CARRIAGE);
  print(&printer, 'H');
  feedPaper(&printer, SHEET);
  REQUIRE(sheets.count() == 1);
  CHECK(sheets.ink(0) == 0);
}

TEST_CASE("HyTypePrinter prints on continuous paper: the next sheet is clean and starts where the last one ended") {
  InkedSheets   sheets;
  HyTypePrinter printer;
  printer.connect(&sheets);
  moveCarriage(&printer, 2 * INCH_OF_CARRIAGE);
  print(&printer, 'H');
  feedPaper(&printer, SHEET + INCH_OF_PAPER);
  print(&printer, 'H');
  feedPaper(&printer, SHEET);
  REQUIRE(sheets.count() == 2);
  CHECK(isOnlyInkOf(sheets, 0, FIRST_CELL, DOTS_PER_INCH));
  CHECK(isOnlyInkOf(sheets, 1, FIRST_CELL + DOTS_PER_INCH, DOTS_PER_INCH));
}

TEST_CASE("HyTypePrinter restored from a snapshot goes on with the sheet, the carriage and the paper it was saved with") {
  const std::unique_ptr<Snapshot> snapshot = std::make_unique<Snapshot>();
  SnapshotWriter                  writer(snapshot.get());
  InkedSheets                     saved;
  InkedSheets                     restored;
  HyTypePrinter                   first;
  HyTypePrinter                   second;
  first.connect(&saved);
  second.connect(&restored);
  moveCarriage(&first, 2 * INCH_OF_CARRIAGE);
  print(&first, 'H');
  feedPaper(&first, INCH_OF_PAPER);
  latch(&first, CARRIAGE_STROBE | INCH_OF_CARRIAGE);
  first.saveTo(&writer);
  SnapshotReader reader(snapshot.get());
  second.restoreFrom(&reader);
  for (HyTypePrinter* printer : { &first, &second }) {
    latch(printer, CARRIAGE_STROBE | INCH_OF_CARRIAGE);
    print(printer, 'x');
    feedPaper(printer, SHEET);
  }
  REQUIRE(restored.count() == 1);
  CHECK(restored.rows(0) == saved.rows(0));
}

TEST_CASE("HyTypePrinter tells the work of a frame: where its carriage and its line are, as parts of the sheet, and where it struck") {
  HyTypePrinter printer;
  CHECK_FALSE(printer.work().isAtWork());
  CHECK(printer.work().down() == doctest::Approx(1.0 / 11));
  moveCarriage(&printer, INCH_OF_CARRIAGE);
  CHECK(printer.work().isAtWork());
  CHECK(printer.work().across() == doctest::Approx(0));
  moveCarriage(&printer, 4 * INCH_OF_CARRIAGE);
  print(&printer, 'A');
  feedPaper(&printer, INCH_OF_PAPER);
  CHECK(printer.work().down() == doctest::Approx(2.0 / 11));
  CHECK(printer.work().strikes().size() == 1);
  CHECK(printer.work().strikes()[0].across() == doctest::Approx(4 / 8.5));
  CHECK(printer.work().strikes()[0].down() == doctest::Approx(1.0 / 11));
  printer.startFrame(SECOND);
  CHECK_FALSE(printer.work().isAtWork());
  CHECK(printer.work().strikes().empty());
  CHECK(printer.work().across() == doctest::Approx(4 / 8.5));
}

TEST_CASE("HyTypePrinter tells when a new sheet comes in, and forgets what it struck on the one before, but not when the paper only goes back") {
  HyTypePrinter printer;
  print(&printer, 'A');
  feedPaper(&printer, -INCH_OF_PAPER / 2);
  CHECK_FALSE(printer.work().hasNewSheet());
  feedPaper(&printer, SHEET);
  CHECK(printer.work().hasNewSheet());
  CHECK(printer.work().strikes().empty());
  printer.startFrame(SECOND);
  CHECK_FALSE(printer.work().hasNewSheet());
}

TEST_CASE("HyTypePrinter restored from a snapshot is as busy as the one that was saved, and ready if the snapshot is older than its speed") {
  const std::unique_ptr<Snapshot> busy = std::make_unique<Snapshot>();
  const std::unique_ptr<Snapshot> old  = std::make_unique<Snapshot>();
  SnapshotWriter                  busyWriter(busy.get());
  SnapshotWriter                  oldWriter(old.get());
  HyTypePrinter                   saved;
  HyTypePrinter                   restored;
  HyTypePaper                     paper;
  feedPaper(&saved, INCH_OF_PAPER);
  saved.saveTo(&busyWriter);
  paper.saveTo(&oldWriter);
  oldWriter.writeWord("UTILOUT", 0);
  oldWriter.writeInt("carriage", 0);
  oldWriter.writeInt("strikes", 0);
  SnapshotReader busyReader(busy.get());
  SnapshotReader oldReader(old.get());
  restored.restoreFrom(&busyReader);
  CHECK(restored.inputLines(1) == (READY_WITHOUT_CHECK | PAPER_STROBE));
  restored.restoreFrom(&oldReader);
  CHECK(restored.inputLines(1) == READY_WITHOUT_CHECK);
}

static void saveAndRestore(const HyTypePrinter& saved, HyTypePrinter* restored) {
  const std::unique_ptr<Snapshot> snapshot = std::make_unique<Snapshot>();
  SnapshotWriter                  writer(snapshot.get());
  saved.saveTo(&writer);
  SnapshotReader reader(snapshot.get());
  restored->restoreFrom(&reader);
}

TEST_CASE("HyTypePrinter restored from a snapshot shows once the letters that its sheet has, each where it was struck, without being at work") {
  const double  oneLetter = 0.1 / 8.5;
  HyTypePrinter saved;
  HyTypePrinter restored;
  moveCarriage(&saved, 2 * INCH_OF_CARRIAGE);
  print(&saved, 'H');
  moveCarriage(&saved, INCH_OF_CARRIAGE / 10);
  print(&saved, 'i');
  feedPaper(&saved, INCH_OF_PAPER / 6);
  moveCarriage(&saved, 3 * INCH_OF_CARRIAGE);
  print(&saved, 'H');
  saveAndRestore(saved, &restored);
  CHECK_FALSE(restored.work().isAtWork());
  CHECK(restored.work().isToShow());
  CHECK(restored.work().hasNewSheet());
  CHECK(restored.work().down() == doctest::Approx((1 + 1.0 / 6) / 11));
  const std::vector<HyTypeStrike>& strikes = restored.work().strikes();
  REQUIRE(strikes.size() == 3);
  CHECK(strikes[0].down() == doctest::Approx(1.0 / 11));
  CHECK(strikes[1].down() == doctest::Approx(1.0 / 11));
  CHECK(strikes[2].down() == doctest::Approx((1 + 1.0 / 6) / 11));
  CHECK(std::abs(strikes[0].across() - 1 / 8.5) < oneLetter / 2);
  CHECK(std::abs(strikes[1].across() - 1.1 / 8.5) < oneLetter / 2);
  CHECK(std::abs(strikes[2].across() - 4.1 / 8.5) < oneLetter / 2);
  restored.startFrame(SECOND);
  CHECK_FALSE(restored.work().isToShow());
}

TEST_CASE("HyTypePrinter restored with a blank sheet has nothing to show") {
  HyTypePrinter saved;
  HyTypePrinter restored;
  feedPaper(&saved, INCH_OF_PAPER);
  saveAndRestore(saved, &restored);
  CHECK_FALSE(restored.work().isToShow());
}
