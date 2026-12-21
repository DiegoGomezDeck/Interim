#include "doctest.h"

#include "fakes/SpruceFontsBuilder.hpp"
#include "press/PressFont.hpp"
#include "press/SpruceFonts.hpp"
#include "press/SpruceWidths.hpp"

#include <vector>


TEST_CASE("SpruceWidths gives a Press character's width in micas from the CharWidth Spruce prints it with, in dots of 1/384 inch, for the font its font set and font number name in the Press file's font directory (Press file format 3; Spruce SpruceFont.d)") {
  SpruceFontsBuilder builder;
  builder.addName(1, "HELVETICA");
  builder.addSegment(1, 0, 'A', 352, 0, {SpruceFontsBuilder::charWidth(48, 0, 2, 0, 34, 40)});
  builder.addSegment(1, 2, 'A', 352, 0, {SpruceFontsBuilder::charWidth(96, 0, 2, 0, 34, 40)});
  const SpruceFonts            fonts(builder.words());
  const std::vector<PressFont> pressFonts = {{0, 0, "HELVETICA", 0, 10, 0}, {1, 3, "HELVETICA", 2, 10, 0}};
  const SpruceWidths           widths(fonts, pressFonts);
  CHECK(widths.width(0, 0, 'A') == 317.5);
  CHECK(widths.width(1, 3, 'A') == 635);
}
