#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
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

#include <algorithm>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_SPRUCE_SERVER = !SpruceServerRun::present();
static const int  EXECUTIVE_CYCLE       = 80000000;
static const int  POLL_CYCLES           = 1000000;
static const int  WIDEST_SHIFT          = 8;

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

static void reportMisses(const SheetPositions& positions) {
  for (const std::string& miss : positions.misses) {
    MESSAGE(miss);
  }
}

TEST_CASE("Spruce print align.press on spruce-server-1/-2 prints its alignment cross where align.press puts it, independently of any emulator: the two rules of its only page, read from the Press file on the second drive, 12700 by 40 micas at (4445, 13970) and 40 by 12700 at (10795, 7620), inked all over on the first sheet at 384 dots per inch, x as scan-lines after Spruce's 84 and y as bits after its 16, up to a whole-line shift of the sheet (Press file format; oracle ref-unpatched/spruce-align)" * doctest::skip(WITHOUT_SPRUCE_SERVER)) {
  const int         capCycle = 230000000;
  const PressFile   press(fileOnSpruceServer("ALIGN.PRESS"));
  const SpruceFonts fonts(fileOnSpruceServer("spruce.fonts"));
  REQUIRE(press.isPress());
  REQUIRE(press.pages().size() == 1);
  SpruceServerRun run(capCycle);
  PrintedSheets   sheets;
  run.connectPageSink(&sheets);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::SPACE, AltoKey::P, AltoKey::R, AltoKey::I, AltoKey::N, AltoKey::T, AltoKey::SPACE,
                                AltoKey::A, AltoKey::L, AltoKey::I, AltoKey::G, AltoKey::N, AltoKey::PERIOD, AltoKey::P, AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::S, AltoKey::RETURN });
  printBy(run, sheets, 1, capCycle);
  REQUIRE(sheets.count() >= 1);
  const SpruceWidths   widths(fonts, press.fonts());
  const SheetPositions cross = positionsOn(sheets.sheet(0), press, press.pages()[0], widths);
  MESSAGE("align.press's rules land on the sheet " << cross.shift << " scan-lines from ContrAlto 2's");
  reportMisses(cross);
  CHECK(cross.rules == 2);
  CHECK(cross.misses.empty());
}

TEST_SUITE_END();
