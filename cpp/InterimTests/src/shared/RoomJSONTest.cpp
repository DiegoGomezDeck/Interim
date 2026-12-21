#include "doctest.h"

#include "RoomJSON.hpp"
#include "RoomPlan.hpp"

#include <stdexcept>
#include <string>


static const std::string MUSIC_AND_SMALLTALK = "{\"name\": \"Alto I Music and Alto II Smalltalk-76\", \"description\": \"Two Altos side by side\", "
                                               "\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"run\": \"xmsmall\", \"label\": \"Alto II XM\"}]}";

TEST_CASE("RoomJSON reads the name and description of a room, as a run file names them") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  CHECK(room.name() == "Alto I Music and Alto II Smalltalk-76");
  CHECK(room.description() == "Two Altos side by side");
}

TEST_CASE("RoomJSON reads the machines of a room in their order, each the run of its Alto and the label it shows") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  REQUIRE(room.size() == 2);
  CHECK(room.machine(0).run() == "music");
  CHECK(room.machine(0).label() == "Alto I");
  CHECK(room.machine(1).run() == "xmsmall");
  CHECK(room.machine(1).label() == "Alto II XM");
}

TEST_CASE("RoomJSON names a room that says no name by its file name without .json, and gives it no description, as RunJSON does a run") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}]}");
  CHECK(room.name() == "music-xmsmall");
  CHECK(room.description().empty());
}

TEST_CASE("RoomJSON refuses a room that is not JSON, as RunJSON refuses a run") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": "),
                       "the room x.json is not JSON (expected a string, true, false, null or a list at character 14)", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a room with no machine") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"name\": \"Empty\"}"),
                       "the room x.json has no machines: it is a list of machines, each with a run and a label", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": []}"),
                       "the room x.json has no machines: it is a list of machines, each with a run and a label", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses machines that are not a list") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": \"music\"}"),
                       "the room x.json says machines \"music\": it is a list of machines, each with a run and a label", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": null}"),
                       "the room x.json says machines null: it is a list of machines, each with a run and a label", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a machine without a run or a label, both strings and not empty, counting the machines from 1 as RunJSON counts the commands") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"label\": \"Alto II XM\"}]}"),
                       "the room x.json has machine 2 without a run or a label: a machine has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\"}]}"),
                       "the room x.json has machine 1 without a run or a label: a machine has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"\", \"label\": \"Alto I\"}]}"),
                       "the room x.json has machine 1 without a run or a label: a machine has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": true, \"label\": \"Alto I\"}]}"),
                       "the room x.json has machine 1 without a run or a label: a machine has both, as strings", std::invalid_argument);
}
