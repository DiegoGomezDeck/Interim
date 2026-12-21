#include "doctest.h"

#include "fakes/PressFileBuilder.hpp"
#include "fakes/PressMarksSpy.hpp"
#include "fakes/PressWidthsFake.hpp"
#include "press/PressFile.hpp"
#include "press/PressPage.hpp"

#include <string>
#include <vector>


static const int SET_X          = 0356;
static const int SET_Y          = 0357;
static const int SHOW           = 0360;
static const int SKIP           = 0361;
static const int SHOW_IMMEDIATE = 0363;
static const int SPACE_X        = 0364;
static const int RESET_SPACE    = 0366;
static const int SPACE          = 0367;
static const int BRIGHTNESS     = 0370;
static const int RECTANGLE      = 0376;
static const int NOP            = 0377;
static const int SHOW_SHORT     = 0;
static const int SKIP_SHORT     = 040;
static const int SHOW_AND_SKIP  = 0100;
static const int SPACE_X_SHORT  = 0140;
static const int FONT           = 0160;

static std::vector<std::string> marksOf(const std::string& dataList, const std::vector<unsigned short>& entityList) {
  PressFileBuilder builder;
  builder.addPage(dataList, entityList);
  builder.addFontDirectory({});
  const PressFile press(builder.words());
  PressMarksSpy   marks;
  PressPage(press, press.pages()[0]).show(PressWidthsFake(), marks);
  return marks.marks();
}

TEST_CASE("PressPage shows a rectangle with its lower left corner at the Set-x and Set-y position, relative to the entity's origin Xe, Ye (Press file format 2.1 Set-x, Set-y, Show-rectangle)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({SET_X, 0, 100, SET_Y, 0, 200, RECTANGLE, 1, 054, 0, 40}, 0, 0, 0, 1000, 2000);
  CHECK(marksOf("", entity) == std::vector<std::string>({"rectangle 300x40 at 1100,2200"}));
}

TEST_CASE("PressPage shows the data list's characters from the entity's begin-byte, each where the one before it ended, by the width of the current font of the entity's font set (Press file format 2.1 Show-characters, Font; 3)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({SET_X, 0, 10, SET_Y, 0, 20, FONT + 2, SHOW, 2}, 1, 1, 2, 0, 0);
  CHECK(marksOf("xAB", entity) == std::vector<std::string>({"A 1/2 at 10,20", "B 1/2 at 231,20"}));
}

TEST_CASE("PressPage advances a space character by Set-space-x's width, or by its font's after Reset-space, and moves by the space width on Space (Press file format 2.1 Set-space-x, Reset-space, Space)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({SPACE_X, 0, 7, SHOW, 3, RESET_SPACE, SHOW, 2, SPACE_X_SHORT, 9, SPACE, SHOW_IMMEDIATE, 'C'}, 0, 0, 5, 0, 0);
  CHECK(marksOf("A BA ", entity) == std::vector<std::string>({"A 0/0 at 0,0", "  0/0 at 101,0", "B 0/0 at 108,0", "A 0/0 at 209,0", "  0/0 at 310,0", "C 0/0 at 369,0"}));
}

TEST_CASE("PressPage reads the short forms: Show-characters-short shows n+1 characters, Skip-characters-short skips n+1, Show-characters-and-skip shows n+1 and skips one, and Skip-characters and the one-byte commands it does not print by move nothing (Press file format 2.1 short forms, command definitions)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({SHOW_SHORT + 1, SKIP_SHORT + 1, SHOW_AND_SKIP, SKIP, 1, BRIGHTNESS, 0, NOP, SHOW_SHORT}, 0, 0, 8, 0, 0);
  CHECK(marksOf("ABcdE.fG", entity) == std::vector<std::string>({"A 0/0 at 0,0", "B 0/0 at 101,0", "E 0/0 at 202,0", "G 0/0 at 303,0"}));
}

TEST_CASE("PressPage shows a page's entities in their order in the entity list, which it finds scanning back from the part's end less its padding by each trailer's entity length, and starts each entity at its origin with font 0 (Press file format 2.1)") {
  std::vector<unsigned short>       entities = PressFileBuilder::entity({FONT + 3, SHOW, 1}, 0, 0, 1, 10, 0);
  const std::vector<unsigned short> second   = PressFileBuilder::entity({SHOW, 1}, 0, 1, 1, 20, 0);
  entities.insert(entities.end(), second.begin(), second.end());
  CHECK(marksOf("AB", entities) == std::vector<std::string>({"A 0/3 at 10,0", "B 0/0 at 20,0"}));
}
