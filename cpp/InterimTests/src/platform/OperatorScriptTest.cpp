#include "doctest.h"

#include "fakes/OperatedRoomSpy.hpp"
#include "running/OperatorScript.hpp"

#include <stdexcept>
#include <string>
#include <vector>


static std::vector<std::string> performed(const std::string& text) {
  OperatedRoomSpy room;
  OperatorScript(text).performOn(&room);
  return room.steps();
}

TEST_CASE("OperatorScript runs its room for the cycles a run step says") {
  CHECK(performed("run 60000000\n") == std::vector<std::string>({"ran 60000000"}));
}

TEST_CASE("OperatorScript types a text, spaces included, at a station of the room, with the Return its \\r stands for, and no Return it does not say") {
  CHECK(performed("type 1 tfu certify 1\\r\ntype 0 ok\n") == std::vector<std::string>({"typed tfu certify 1\r at 1", "typed ok at 0"}));
}

TEST_CASE("OperatorScript types a Return alone") {
  CHECK(performed("type 0 \\r\n") == std::vector<std::string>({"typed \r at 0"}));
}

TEST_CASE("OperatorScript saves the Trident pack of a station in a file") {
  CHECK(performed("save 0 disks/trident/ivy.dsk300\n") == std::vector<std::string>({"saved disks/trident/ivy.dsk300 of 0"}));
}

TEST_CASE("OperatorScript saves a snapshot of the whole room in a file") {
  CHECK(performed("snapshot snapshots/trek.snapshot\n") == std::vector<std::string>({"snapshot in snapshots/trek.snapshot"}));
}

TEST_CASE("OperatorScript saves a picture of the screen of a station in a file") {
  CHECK(performed("picture 1 pictures/ivy.png\n") == std::vector<std::string>({"picture pictures/ivy.png of 1"}));
}

TEST_CASE("OperatorScript waits for a text, spaces included, on the screen of a station, for the cycles an await step says at most") {
  OperatedRoomSpy room;
  room.showAfter(1, "no errors");
  OperatorScript("await 0 900000000 no errors\nsnapshot done.snapshot\n").performOn(&room);
  CHECK(room.steps().back() == "snapshot in done.snapshot");
  CHECK(room.ran() < 900000000);
}

TEST_CASE("OperatorScript performs its steps in order and skips the empty lines between them") {
  CHECK(performed("run 1\n\ntype 0 a\nrun 2\n") == std::vector<std::string>({"ran 1", "typed a at 0", "ran 2"}));
}

TEST_CASE("OperatorScript refuses a line that is no step, before it performs any") {
  CHECK_THROWS_WITH_AS(OperatorScript("run 1\njump 2\n"), "line 2 of the operator script, \"jump 2\", is no run, type, save, snapshot, picture or await", std::invalid_argument);
  CHECK_THROWS_WITH_AS(OperatorScript("run soon\n"), "line 1 of the operator script, \"run soon\", is no run, type, save, snapshot, picture or await", std::invalid_argument);
  CHECK_THROWS_WITH_AS(OperatorScript("snapshot\n"), "line 1 of the operator script, \"snapshot\", is no run, type, save, snapshot, picture or await", std::invalid_argument);
  CHECK_THROWS_WITH_AS(OperatorScript("type 0\n"), "line 1 of the operator script, \"type 0\", is no run, type, save, snapshot, picture or await", std::invalid_argument);
}

TEST_CASE("OperatorScript knows the cycles that its run and await steps add up to at most") {
  CHECK(OperatorScript("run 60\ntype 0 a\nrun 30\nawait 0 10 ok\nsave 0 ivy.dsk300\n").cycles() == 100);
}
