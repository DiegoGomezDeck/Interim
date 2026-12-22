#include "doctest.h"

#include "fakes/PressCommands.hpp"
#include "fakes/PressFileBuilder.hpp"
#include "fakes/PressMarksSpy.hpp"
#include "fakes/PressWidthsFake.hpp"
#include "press/PressFile.hpp"
#include "press/PressPage.hpp"

#include <string>
#include <vector>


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
  const std::vector<unsigned short> entity = PressFileBuilder::entity({PressCommands::SET_X, 0, 100, PressCommands::SET_Y, 0, 200, PressCommands::RECTANGLE, 1, 054, 0, 40}, 0, 0, 0, 1000, 2000);
  CHECK(marksOf("", entity) == std::vector<std::string>({"rectangle 300x40 at 1100,2200"}));
}

TEST_CASE("PressPage shows the data list's characters from the entity's begin-byte, each where the one before it ended, by the width of the current font of the entity's font set (Press file format 2.1 Show-characters, Font; 3)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({PressCommands::SET_X, 0, 10, PressCommands::SET_Y, 0, 20, PressCommands::FONT + 2, PressCommands::SHOW, 2}, 1, 1, 2, 0, 0);
  CHECK(marksOf("xAB", entity) == std::vector<std::string>({"A 1/2 at 10,20", "B 1/2 at 231,20"}));
}

TEST_CASE("PressPage advances a space character by Set-space-x's width, or by its font's after Reset-space, and moves by the space width on Space (Press file format 2.1 Set-space-x, Reset-space, Space)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({PressCommands::SPACE_X, 0, 7, PressCommands::SHOW, 3, PressCommands::RESET_SPACE, PressCommands::SHOW, 2, PressCommands::SPACE_X_SHORT, 9, PressCommands::SPACE, PressCommands::SHOW_IMMEDIATE, 'C'}, 0, 0, 5, 0, 0);
  CHECK(marksOf("A BA ", entity) == std::vector<std::string>({"A 0/0 at 0,0", "  0/0 at 101,0", "B 0/0 at 108,0", "A 0/0 at 209,0", "  0/0 at 310,0", "C 0/0 at 369,0"}));
}

TEST_CASE("PressPage reads the short forms: Show-characters-short shows n+1 characters, Skip-characters-short skips n+1, Show-characters-and-skip shows n+1 and skips one, and Skip-characters and the one-byte commands it does not print by move nothing (Press file format 2.1 short forms, command definitions)") {
  const std::vector<unsigned short> entity = PressFileBuilder::entity({PressCommands::SHOW_SHORT + 1, PressCommands::SKIP_SHORT + 1, PressCommands::SHOW_AND_SKIP, PressCommands::SKIP, 1, PressCommands::BRIGHTNESS, 0, PressCommands::NOP, PressCommands::SHOW_SHORT}, 0, 0, 8, 0, 0);
  CHECK(marksOf("ABcdE.fG", entity) == std::vector<std::string>({"A 0/0 at 0,0", "B 0/0 at 101,0", "E 0/0 at 202,0", "G 0/0 at 303,0"}));
}

TEST_CASE("PressPage shows a page's entities in their order in the entity list, which it finds scanning back from the part's end less its padding by each trailer's entity length, and starts each entity at its origin with font 0 (Press file format 2.1)") {
  std::vector<unsigned short>       entities = PressFileBuilder::entity({PressCommands::FONT + 3, PressCommands::SHOW, 1}, 0, 0, 1, 10, 0);
  const std::vector<unsigned short> second   = PressFileBuilder::entity({PressCommands::SHOW, 1}, 0, 1, 1, 20, 0);
  entities.insert(entities.end(), second.begin(), second.end());
  CHECK(marksOf("AB", entities) == std::vector<std::string>({"A 0/3 at 10,0", "B 0/0 at 20,0"}));
}
