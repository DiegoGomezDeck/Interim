#include "doctest.h"

#include "snapshots/RoomFile.hpp"

#include <string>


static const std::string ROOM = "{\"machines\": [{\"label\": \"One\", \"drive0\": null}, {\"label\": \"Two\", \"drive0\": null}]}";
static const std::string RUN  = "{\"drive0\": null}";

TEST_CASE("RoomFile reads the room of a room file, or a run file as a room of one Alto, named by the file with no folder") {
  CHECK(RoomFile("rooms/two.json", ROOM).room().size() == 2);
  CHECK(RoomFile("rooms/two.json", ROOM).room().name() == "two");
  CHECK(RoomFile("runs/one.json", RUN).room().size() == 1);
  CHECK(RoomFile("runs/one.json", RUN).room().machine(0).run().file() == "one.json");
}

TEST_CASE("RoomFile at a path is the demo of its folder and its name, as the lobby knows it") {
  CHECK(RoomFile::at("/some/resources/rooms/two.json", ROOM).demo() == "rooms/two.json");
  CHECK(RoomFile::at("two.json", ROOM).demo() == "two.json");
  CHECK(RoomFile::at("../two.json", ROOM).demo() == "two.json");
  CHECK(RoomFile::at("rooms/..", ROOM).demo() == "room.json");
  CHECK(RoomFile::at("", ROOM).demo() == "room.json");
}

TEST_CASE("RoomFile tells whether this version can read it") {
  CHECK(RoomFile("rooms/two.json", ROOM).isReadable());
  CHECK_FALSE(RoomFile("rooms/two.json", "{\"machines\": []}").isReadable());
  CHECK_FALSE(RoomFile("rooms/two.json", "no JSON").isReadable());
}
