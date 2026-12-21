#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "fakes/SpruceFontsBuilder.hpp"
#include "press/PressFont.hpp"
#include "press/PressSheetCheck.hpp"
#include "press/PrintedSheet.hpp"
#include "press/SpruceFonts.hpp"
#include "press/SpruceWidths.hpp"

#include <memory>
#include <vector>


static const int ONE_INCH = 2540;
static const int SHIFT    = -4;

static SpruceFonts helvetica() {
  SpruceFontsBuilder builder;
  builder.addName(1, "HELVETICA");
  builder.addSegment(1, 0, 'A', 352, 0, {SpruceFontsBuilder::charWidth(36, 0, 2, 0, 34, 40)});
  return SpruceFonts(builder.words());
}

static void ink(PrintedPage& page, int scanLine, int bit) {
  page.setWord(scanLine, bit / 16, (unsigned short) (page.word(scanLine, bit / 16) | (0100000 >> (bit % 16))));
}

TEST_CASE("PressSheetCheck finds ink in the box of a character's raster, from its CharWidth offsets and dimensions, around its origin on the sheet: its x in micas as scan-lines of 1/384 inch after Spruce's 84 on the Dover, less the sheet's whole-line shift, and its y as bits after Spruce's 16 (Spruce SpruceShow.bcpl, ShowCharMc.mu; oracle ref-unpatched/spruce-align)") {
  const SpruceFonts            fonts = helvetica();
  const SpruceWidths           widths(fonts, {{0, 0, "HELVETICA", 0, 10, 0}});
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  ink(*page, 384 + 84 + SHIFT + 2 + 33, 384 + 16 + 39);
  const PrintedSheet           sheet(*page);
  PressSheetCheck              check(widths, sheet, SHIFT);
  check.showCharacter(0, 0, 'A', ONE_INCH, ONE_INCH);
  check.showCharacter(0, 0, 'A', ONE_INCH, 2 * ONE_INCH);
  check.showCharacter(0, 0, ' ', ONE_INCH, 2 * ONE_INCH);
  CHECK(check.inked() == 1);
  REQUIRE(check.misses().size() == 1);
  CHECK(check.misses()[0] == "A 0/0 at 2540,5080 micas: no ink in scan-lines 466..499, bits 784..823");
}

TEST_CASE("PressSheetCheck counts a character whose raster's bottom is past bit 4095 as off the page, as Spruce's ShowChar does not place it, and wants no ink in its box wrapped round the scan-line; one whose bottom is on the page and whose top is past bit 4095 it wants inked in its part wrapped round to bit 0, as Orbit's 12-bit y address wraps (Spruce ShowCharMc.mu \"test b < 4096\", error 703 \"would lie off the page\"; Orbit guide 1)") {
  const SpruceFonts            fonts = helvetica();
  const SpruceWidths           widths(fonts, {{0, 0, "HELVETICA", 0, 10, 0}});
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  ink(*page, 1011 + 84 + SHIFT + 2, 10);
  const PrintedSheet           sheet(*page);
  PressSheetCheck              check(widths, sheet, SHIFT);
  check.showCharacter(0, 0, 'A', 6687, 27235);
  check.showCharacter(0, 0, 'A', 6687, 26882);
  CHECK(check.offPage() == 1);
  CHECK(check.inked() == 1);
  CHECK(check.wrapped() == 1);
  CHECK(check.misses().empty());
}

TEST_CASE("PressSheetCheck wants a rectangle inked all over on the sheet, but for a bit at each edge, where Spruce rounds (Press file format 2.1 Show-rectangle; Spruce SpruceShow.bcpl ShowRectangle)") {
  const SpruceFonts            fonts = helvetica();
  const SpruceWidths           widths(fonts, {});
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  for (int scanLine = 384 + 84 + SHIFT + 1; scanLine < 422 + 84 + SHIFT - 1; scanLine++) {
    for (int bit = 384 + 16 + 1; bit < 390 + 16 - 1; bit++) {
      ink(*page, scanLine, bit);
    }
  }
  const PrintedSheet           sheet(*page);
  PressSheetCheck              check(widths, sheet, SHIFT);
  check.showRectangle(ONE_INCH, ONE_INCH, 254, 40);
  check.showRectangle(ONE_INCH, 2 * ONE_INCH, 254, 40);
  CHECK(check.rules() == 1);
  CHECK(check.misses().size() == 1);
}
