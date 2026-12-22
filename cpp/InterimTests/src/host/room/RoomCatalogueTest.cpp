#include "doctest.h"

#include "fakes/RunFolderFake.hpp"
#include "room/RoomCatalogue.hpp"

#include <string>


static std::string roomNamed(const std::string& name) {
  return "{\"name\": \"" + name + "\", \"machines\": [{\"label\": \"Alto I\", \"drive0\": null}, {\"label\": \"Alto II XM\", \"drive0\": null}]}";
}

TEST_CASE("RoomCatalogue has the rooms of its folder's room files, sorted by file name as RunCatalogue sorts runs, each with its file") {
  RunFolderFake folder;
  folder.add("st72-st76.json", roomNamed("Smalltalks"));
  folder.add("music-xmsmall.json", roomNamed("Music and Smalltalk-76"));
  const RoomCatalogue rooms(&folder);
  REQUIRE(rooms.size() == 2);
  CHECK(rooms.file(0) == "music-xmsmall.json");
  CHECK(rooms.room(0).name() == "Music and Smalltalk-76");
  CHECK(rooms.file(1) == "st72-st76.json");
  CHECK(rooms.room(1).name() == "Smalltalks");
  CHECK(rooms.problems().empty());
}

TEST_CASE("RoomCatalogue leaves out the web launcher's index.json, the files that are not .json and the hidden ones, as RunCatalogue does") {
  RunFolderFake folder;
  folder.add("index.json", "[\"music-xmsmall.json\"]");
  folder.add("README", "rooms");
  folder.add(".hidden.json", roomNamed("Hidden"));
  folder.add("music-xmsmall.json", roomNamed("Music and Smalltalk-76"));
  const RoomCatalogue rooms(&folder);
  REQUIRE(rooms.size() == 1);
  CHECK(rooms.file(0) == "music-xmsmall.json");
}

TEST_CASE("RoomCatalogue leaves out a room that RoomJSON refuses and keeps why, one problem a room, as RunCatalogue keeps the runs it cannot read") {
  RunFolderFake folder;
  folder.add("empty.json", "{\"name\": \"Empty\", \"machines\": []}");
  folder.add("music-xmsmall.json", roomNamed("Music and Smalltalk-76"));
  folder.add("nope.json", "{\"machines\": [{\"label\": \"Nope\"}]}");
  const RoomCatalogue rooms(&folder);
  REQUIRE(rooms.size() == 1);
  CHECK(rooms.file(0) == "music-xmsmall.json");
  REQUIRE(rooms.problems().size() == 2);
  CHECK(rooms.problems()[0].find("empty.json") != std::string::npos);
  CHECK(rooms.problems()[1] == "machine 1 of the room nope.json has no drive0: it names the pack of drive 0, or null");
}

TEST_CASE("RoomCatalogue of a folder it cannot list has no room and says why") {
  RunFolderFake folder;
  folder.failToList("no room folder rooms");
  const RoomCatalogue rooms(&folder);
  CHECK(rooms.size() == 0);
  REQUIRE(rooms.problems().size() == 1);
  CHECK(rooms.problems()[0] == "no room folder rooms");
}
