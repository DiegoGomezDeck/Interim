#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/SpruceServerRun.hpp"
#include "acceptance/TwoDiskPack.hpp"
#include "files/DiskPackFile.hpp"
#include "input/AltoKey.hpp"
#include "press/PressFile.hpp"
#include "press/PressPage.hpp"
#include "press/PressSheetCheck.hpp"
#include "press/PrintedSheets.hpp"
#include "press/SpruceFonts.hpp"
#include "press/SpruceWidths.hpp"
#include "snapshot/SnapshotCopy.hpp"

#include <algorithm>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_SPRUCE_SERVER = !SpruceServerRun::present();
static const bool LONG_SKIPPED          = WITHOUT_SPRUCE_SERVER || !LongAcceptanceTests::requested();
static const int  EXECUTIVE_CYCLE       = 80000000;
static const int  POLL_CYCLES           = 1000000;
static const int  WIDEST_SHIFT          = 8;
static const int  SCAN_LINE_CYCLES      = 1681;
static const int  PAGE_CYCLE_SCAN_LINES = 3500;
static const int  PAGE_CYCLE            = PAGE_CYCLE_SCAN_LINES * SCAN_LINE_CYCLES;

struct SheetPositions {
  int                      shift;
  int                      inked;
  int                      offPage;
  int                      wrapped;
  int                      rules;
  std::vector<std::string> misses;
};

static std::vector<unsigned short> fileOnSpruceServer(const std::string& name) {
  DiskPackFile first(AltoIIDisks::goodDiabloPath("spruce-server-1.dsk"));
  DiskPackFile second(AltoIIDisks::goodDiabloPath("spruce-server-2.dsk"));
  return PackFileWords::of(TwoDiskPack(&first, &second), name);
}

static SheetPositions positionsAt(const PrintedSheet& sheet, const PressFile& press, const PressPart& page, const SpruceWidths& widths, int shift) {
  PressSheetCheck check(widths, sheet, shift);
  PressPage(press, page).show(widths, check);
  return {shift, check.inked(), check.offPage(), check.wrapped(), check.rules(), check.misses()};
}

static SheetPositions positionsOn(const PrintedSheet& sheet, const PressFile& press, const PressPart& page, const SpruceWidths& widths) {
  std::vector<SheetPositions> shifts;
  int                         most = 0;
  for (int shift = -WIDEST_SHIFT; shift <= WIDEST_SHIFT; shift++) {
    shifts.push_back(positionsAt(sheet, press, page, widths, shift));
    most = std::max(most, shifts.back().inked + shifts.back().rules);
  }
  std::vector<SheetPositions> best;
  for (const SheetPositions& positions : shifts) {
    if (positions.inked + positions.rules == most) {
      best.push_back(positions);
    }
  }
  return best[best.size() / 2];
}

static void printBy(SpruceServerRun& run, const PrintedSheets& sheets, int count, int capCycle) {
  while (run.cycle() < capCycle && sheets.count() < count) {
    run.runUntil(std::min(run.cycle() + POLL_CYCLES, capCycle));
  }
}

static std::vector<AltoKey> sprucePrintAlign() {
  return { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::SPACE, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::N, AltoKey::T, AltoKey::SPACE,
           AltoKey::A, AltoKey::L, AltoKey::I, AltoKey::G, AltoKey::N, AltoKey::PERIOD, AltoKey::P, AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::S, AltoKey::RETURN };
}

static void reportMisses(const SheetPositions& positions) {
  for (const std::string& miss : positions.misses) {
    MESSAGE(miss);
  }
}

TEST_CASE("Spruce print align.press on spruce-server-1/-2 prints its alignment cross where align.press puts it, independently of any emulator: the two rules of its only page, read from the Press file on the second drive, 12700 by 40 micas at (4445, 13970) and 40 by 12700 at (10795, 7620), inked all over on the first sheet at 384 dots per inch, x as scan-lines after Spruce's 84 and y as bits after its 16, up to a whole-line shift of the sheet, and Spruce's break page follows it one page cycle, a second, later (Press file format; Orbit guide 3.2)" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  const int         capCycle = 230000000;
  const PressFile   press(fileOnSpruceServer("ALIGN.PRESS"));
  const SpruceFonts fonts(fileOnSpruceServer("spruce.fonts"));
  REQUIRE(press.isPress());
  REQUIRE(press.pages().size() == 1);
  SpruceServerRun run(capCycle);
  PrintedSheets   sheets(run.clock());
  run.connectPageSink(&sheets);
  run.typeAt(EXECUTIVE_CYCLE, sprucePrintAlign());
  printBy(run, sheets, 2, capCycle);
  REQUIRE(sheets.count() == 2);
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
  const SpruceWidths   widths(fonts, press.fonts());
  const SheetPositions cross = positionsOn(sheets.sheet(0), press, press.pages()[0], widths);
  MESSAGE("align.press's rules land on the sheet " << cross.shift << " scan-lines from ContrAlto 2's");
  reportMisses(cross);
  CHECK(cross.rules == 2);
  CHECK(cross.misses.empty());
}

TEST_CASE("Spruce print align.press on spruce-server-1/-2, saved to a snapshot half way through imaging the alignment cross and restored in another run with copies of its packs, prints there the cross where align.press puts it and the break page one page cycle later (Press file format; Orbit guide 2.1, 3.2)" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  const int         savedCycle = 213500000;
  const int         capCycle   = 230000000;
  const PressFile   press(fileOnSpruceServer("ALIGN.PRESS"));
  const SpruceFonts fonts(fileOnSpruceServer("spruce.fonts"));
  SpruceServerRun   saved(savedCycle);
  PrintedSheets     savedSheets(saved.clock());
  saved.connectPageSink(&savedSheets);
  saved.typeAt(EXECUTIVE_CYCLE, sprucePrintAlign());
  saved.runUntil(savedCycle);
  REQUIRE(savedSheets.count() == 0);
  SpruceServerRun restored(capCycle);
  PrintedSheets   sheets(restored.clock());
  restored.connectPageSink(&sheets);
  saved.copyPacksTo(&restored);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.cycle() == savedCycle);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  printBy(restored, sheets, 2, capCycle);
  REQUIRE(sheets.count() == 2);
  const SpruceWidths   widths(fonts, press.fonts());
  const SheetPositions cross = positionsOn(sheets.sheet(0), press, press.pages()[0], widths);
  reportMisses(cross);
  CHECK(cross.rules == 2);
  CHECK(cross.misses.empty());
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
}

TEST_CASE("Spruce print altousersprimer.press pages 1 to 2 on spruce-server-1/-2 prints every character and rule of the Alto User's Primer's title page and contents page where the Press file puts them, independently of any emulator: ink in each character's raster box, from the CharWidth Spruce prints it with in spruce.fonts, around its origin on the sheet, contents page first in the Dover's face-up order; on the contents page the 37 characters of the HELVETICA8 line \"This document is for XEROX internal use only\" at y 27235 micas, whose rasters start past bit 4095, are left off with no ink, as Spruce's break page reports them lying off the page; on the title page the same line in HELVETICA10 at y 26882 micas is printed clipped, the bottoms of its 37 characters' rasters on the page and their tops wrapped round to the sheet's bottom edge, as Spruce only checks a raster's bottom against bit 4096 and Orbit's y address has 12 bits; Spruce's break page is the third sheet, and the three come out one page cycle apart (Spruce ShowCharMc.mu, error 703; Orbit guide 1, 3.2)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int         capCycle = 297500000;
  const PressFile   press(fileOnSpruceServer("altousersprimer.press"));
  const SpruceFonts fonts(fileOnSpruceServer("spruce.fonts"));
  REQUIRE(press.isPress());
  SpruceServerRun run(capCycle);
  PrintedSheets   sheets(run.clock());
  run.connectPageSink(&sheets);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::SPACE, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::N, AltoKey::T, AltoKey::SPACE,
                                AltoKey::A, AltoKey::L, AltoKey::T, AltoKey::O, AltoKey::U, AltoKey::S, AltoKey::E, AltoKey::R, AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::M, AltoKey::E, AltoKey::R,
                                AltoKey::PERIOD, AltoKey::P, AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::S, AltoKey::SPACE, AltoKey::P, AltoKey::A, AltoKey::G, AltoKey::E, AltoKey::S, AltoKey::SPACE,
                                AltoKey::DIGIT_1, AltoKey::SPACE, AltoKey::T, AltoKey::O, AltoKey::SPACE, AltoKey::DIGIT_2, AltoKey::RETURN });
  printBy(run, sheets, 3, capCycle);
  REQUIRE(sheets.count() == 3);
  CHECK(sheets.cycle(1) - sheets.cycle(0) == PAGE_CYCLE);
  CHECK(sheets.cycle(2) - sheets.cycle(1) == PAGE_CYCLE);
  const SpruceWidths   widths(fonts, press.fonts());
  const SheetPositions contents = positionsOn(sheets.sheet(0), press, press.pages()[1], widths);
  const SheetPositions title    = positionsOn(sheets.sheet(1), press, press.pages()[0], widths);
  MESSAGE("The contents page's " << contents.inked << " characters land on the sheet " << contents.shift << " scan-lines from ContrAlto 2's, the title page's " << title.inked << " " << title.shift << " scan-lines");
  reportMisses(contents);
  reportMisses(title);
  CHECK(contents.misses.empty());
  CHECK(contents.offPage == 37);
  CHECK(title.misses.empty());
  CHECK(title.offPage == 0);
  CHECK(title.wrapped == 37);
}

TEST_SUITE_END();
