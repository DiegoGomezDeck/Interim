#include "doctest.h"

#include "fakes/PressCommands.hpp"
#include "fakes/PressFileBuilder.hpp"
#include "fakes/PressMarksSpy.hpp"
#include "fakes/PressWidthsFake.hpp"
#include "press/PressEntity.hpp"
#include "press/PressFile.hpp"

#include <string>
#include <vector>


static const int SHOW_ONE = PressCommands::SHOW_SHORT;

static std::vector<std::string> marksOf(const std::string& dataList, const std::vector<int>& commands) {
  const std::vector<unsigned short> entity = PressFileBuilder::entity(commands, 0, 0, (int) dataList.size(), 0, 0);
  const int                         first  = (int) PressFileBuilder::bytes(dataList).size() + 1;
  PressFileBuilder                  builder;
  PressMarksSpy                     marks;
  builder.addPage(dataList, entity);
  builder.addFontDirectory({});
  const PressFile press(builder.words());
  PressEntity(press, 0, first, first + (int) entity.size()).show(PressWidthsFake(), marks);
  return marks.marks();
}

TEST_CASE("PressEntity skips the bytes of its own list that Skip-control-bytes-immediate counts (Press file format 2.1)") {
  CHECK(marksOf("AB", {PressCommands::SKIP_CONTROL_IMMEDIATE, 2, PressCommands::SHOW, 2, SHOW_ONE}) == std::vector<std::string>({"A 0/0 at 0,0"}));
}

TEST_CASE("PressEntity takes the one-byte argument of Only-on-copy, Set-hue and Set-saturation, which move nothing (Press file format 2.1)") {
  const int commands[] = {PressCommands::ONLY_ON_COPY, PressCommands::HUE, PressCommands::SATURATION};
  for (const int command : commands) {
    CAPTURE(command);
    CHECK(marksOf("AB", {command, SHOW_ONE, SHOW_ONE}) == std::vector<std::string>({"A 0/0 at 0,0"}));
  }
}

TEST_CASE("PressEntity skips the bytes of the data list that Skip-control-bytes counts in two bytes, and takes its type (Press file format 2.1)") {
  const std::string dataList = std::string(256, 'x') + "AB";
  CHECK(marksOf(dataList, {PressCommands::SKIP_CONTROL, 1, 0, SHOW_ONE, SHOW_ONE}) == std::vector<std::string>({"A 0/0 at 0,0"}));
}

TEST_CASE("PressEntity moves up by Set-space-y's height at each space (Press file format 2.1)") {
  CHECK(marksOf("A B", {PressCommands::SPACE_Y, 0, 30, PressCommands::SHOW, 3}) == std::vector<std::string>({"A 0/0 at 0,0", "  0/0 at 101,0", "B 0/0 at 101,30"}));
}

TEST_CASE("PressEntity skips the words of the data list that Show-object counts, as it draws no object (Press file format 2.1)") {
  CHECK(marksOf("wordsABCDE", {PressCommands::SHOW_OBJECT, 0, 3, SHOW_ONE}) == std::vector<std::string>({"B 0/0 at 0,0"}));
}

TEST_CASE("PressEntity skips the words of the data list that Show-dots and Show-dots-opaque count in four bytes, as it draws no dots (Press file format 2.1)") {
  const int commands[] = {PressCommands::SHOW_DOTS, PressCommands::SHOW_DOTS_OPAQUE};
  for (const int command : commands) {
    CAPTURE(command);
    CHECK(marksOf("wordsABCDE", {command, 0, 0, 0, 3, SHOW_ONE}) == std::vector<std::string>({"B 0/0 at 0,0"}));
  }
}
