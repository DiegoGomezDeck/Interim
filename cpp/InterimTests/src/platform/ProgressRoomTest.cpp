#include "doctest.h"

#include "fakes/OperatedRoomSpy.hpp"
#include "running/ProgressRoom.hpp"

#include <sstream>
#include <string>
#include <vector>


TEST_CASE("ProgressRoom says each twentieth of its cycles that its room has run") {
  OperatedRoomSpy    room;
  std::ostringstream out;
  ProgressRoom       progress(&room, 40, out);
  progress.runFor(3);
  CHECK(out.str() == "  5%\n");
  progress.runFor(2);
  CHECK(out.str() == "  5%\n 10%\n");
}

TEST_CASE("ProgressRoom stops its room at each twentieth of a long run, to say it as soon as it is run") {
  OperatedRoomSpy    room;
  std::ostringstream out;
  ProgressRoom       progress(&room, 40, out);
  progress.runFor(5);
  CHECK(room.steps() == std::vector<std::string>({"ran 2", "ran 2", "ran 1"}));
}

TEST_CASE("ProgressRoom ends at 100% when its cycles are no multiple of twenty") {
  OperatedRoomSpy    room;
  std::ostringstream out;
  ProgressRoom       progress(&room, 1999, out);
  progress.runFor(1999);
  CHECK(out.str().find(" 95%\n100%\n") != std::string::npos);
}

TEST_CASE("ProgressRoom types at its room and saves its packs, its snapshot and its pictures") {
  OperatedRoomSpy    room;
  std::ostringstream out;
  ProgressRoom       progress(&room, 40, out);
  progress.type(1, "IFS\r");
  progress.savePack(0, "ivy.dsk300");
  progress.saveSnapshot("mail.snapshot");
  progress.savePicture(1, "ivy.png");
  CHECK(room.steps() == std::vector<std::string>({"typed IFS\r at 1", "saved ivy.dsk300 of 0", "snapshot in mail.snapshot", "picture ivy.png of 1"}));
  CHECK(out.str() == "");
}

TEST_CASE("ProgressRoom tells whether a station of its room shows a text") {
  OperatedRoomSpy    room;
  std::ostringstream out;
  ProgressRoom       progress(&room, 40, out);
  room.showAfter(0, "IFS");
  CHECK(progress.shows(0, "IFS"));
  CHECK_FALSE(progress.shows(0, "Trek"));
}

TEST_CASE("ProgressRoom tells whether a station of its room is in Swat") {
  OperatedRoomSpy    room;
  std::ostringstream out;
  ProgressRoom       progress(&room, 40, out);
  CHECK_FALSE(progress.isInSwat(0));
  room.fallIntoSwatAfter(0);
  CHECK(progress.isInSwat(0));
}
