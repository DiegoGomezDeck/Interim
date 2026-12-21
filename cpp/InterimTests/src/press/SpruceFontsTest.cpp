#include "doctest.h"

#include "fakes/SpruceFontsBuilder.hpp"
#include "press/PressFont.hpp"
#include "press/SpruceFonts.hpp"


static const int HELVETICA  = 1;
static const int TIMESROMAN = 2;
static const int TEN_POINTS = 352;
static const int BOLD       = 2;

static SpruceFonts fonts() {
  SpruceFontsBuilder builder;
  builder.addName(HELVETICA, "HELVETICA");
  builder.addName(TIMESROMAN, "TIMESROMAN");
  builder.addSegment(TIMESROMAN, 0, 'A', TEN_POINTS, 0, {SpruceFontsBuilder::charWidth(30, 0, 1, 0, 28, 40)});
  builder.addSegment(HELVETICA, BOLD, 'A', TEN_POINTS, 0, {SpruceFontsBuilder::charWidth(36, 0100000, 2, 0, 34, 40), SpruceFontsBuilder::charWidth(35, 0, 4, 0, 30, 40)});
  builder.addSegment(HELVETICA, BOLD, 'A', 282, 0, {SpruceFontsBuilder::charWidth(29, 0, 2, 0, 27, 32)});
  builder.addSegment(HELVETICA, BOLD, 'A', TEN_POINTS, 5400, {SpruceFontsBuilder::charWidth(0, 0, 0, 2, 40, 34)});
  return SpruceFonts(builder.words());
}

TEST_CASE("SpruceFonts gives a character's CharWidth from the character segment its index names for the Press font's family, face, size in micas and rotation: the width WS in dots with its fraction, and the offsets OS, OB and dimensions DS, DB of its raster (Font Representations and Formats, IX entries; Spruce SpruceFont.d CharWidth)") {
  const CharWidth b = fonts().charWidth({0, 0, "HELVETICA", BOLD, 10, 0}, 'B');
  CHECK(b.ws == 35);
  CHECK(b.os == 4);
  CHECK(b.ob == 0);
  CHECK(b.ds == 30);
  CHECK(b.db == 40);
  CHECK(fonts().charWidth({0, 0, "HELVETICA", BOLD, 10, 0}, 'A').ws == 36.5);
  CHECK(fonts().charWidth({0, 0, "HELVETICA", BOLD, 8, 0}, 'A').ws == 29);
  CHECK(fonts().charWidth({0, 0, "TIMESROMAN", 0, 10, 0}, 'A').ws == 30);
}

TEST_CASE("SpruceFonts substitutes for a size it lacks the family's nearest size in the same face and rotation, as Spruce reports \"Font HELVETICA10 substituted for font HELVETICA12\" printing altousersprimer.press") {
  CHECK(fonts().charWidth({0, 0, "HELVETICA", BOLD, 12, 0}, 'A').ws == 36.5);
}

TEST_CASE("SpruceFonts gives a character outside its segment no raster, DB -1 as Spruce's DBNonExCode, and no width (Spruce SpruceFont.d)") {
  const CharWidth missing = fonts().charWidth({0, 0, "HELVETICA", BOLD, 10, 0}, 'Z');
  CHECK(missing.ws == 0);
  CHECK(missing.db == -1);
}
