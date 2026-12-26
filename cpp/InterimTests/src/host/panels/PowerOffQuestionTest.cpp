#include "doctest.h"

#include "panels/PowerOffQuestion.hpp"


TEST_CASE("PowerOffQuestion asks whether to power off the Alto it names and says what goes on") {
  CHECK(PowerOffQuestion::question("Alan") == "Power off Alan?");
  CHECK(PowerOffQuestion::confirmation() == "Power off");
}

TEST_CASE("PowerOffQuestion warns that the Alto loses its memory and keeps its disks") {
  CHECK(PowerOffQuestion::warning() == "Whatever it has in memory is lost. Its disks stay as they are.");
}
