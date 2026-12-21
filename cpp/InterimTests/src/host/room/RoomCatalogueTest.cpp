#include "doctest.h"

#include "RunCatalogue.hpp"
#include "fakes/RunFolderFake.hpp"
#include "room/RoomCatalogue.hpp"

#include <string>


static RunFolderFake musicAndSmalltalkRuns() {
  RunFolderFake folder;
  folder.add("music.json", "{\"name\": \"Smalltalk-72 Music System\", \"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}");
  folder.add("xmsmall.json", "{\"name\": \"Executive and Smalltalk-76\", \"drive0\": \"contralto2/Disks/xmsmall.dsk\"}");
  return folder;
}

static std::string roomNamed(const std::string& name) {
  return "{\"name\": \"" + name + "\", \"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"run\": \"xmsmall\", \"label\": \"Alto II XM\"}]}";
}

TEST_CASE("RoomCatalogue has the rooms of its folder's room files, sorted by file name as RunCatalogue sorts runs, each with its file and its machines' runs from the run catalogue") {
  const RunFolderFake runFolder = musicAndSmalltalkRuns();
  const RunCatalogue  runs(&runFolder);
  RunFolderFake       roomFolder;
  roomFolder.add("st72-st76.json", roomNamed("Smalltalks"));
  roomFolder.add("music-xmsmall.json", roomNamed("Music and Smalltalk-76"));
  const RoomCatalogue rooms(&roomFolder, &runs);
  REQUIRE(rooms.size() == 2);
  CHECK(rooms.file(0) == "music-xmsmall.json");
  CHECK(rooms.room(0).name() == "Music and Smalltalk-76");
  CHECK(rooms.room(0).machine(1).run().file() == "xmsmall.json");
  CHECK(rooms.file(1) == "st72-st76.json");
  CHECK(rooms.room(1).name() == "Smalltalks");
  CHECK(rooms.problems().empty());
}

TEST_CASE("RoomCatalogue leaves out the web launcher's index.json, the files that are not .json and the hidden ones, as RunCatalogue does") {
  const RunFolderFake runFolder = musicAndSmalltalkRuns();
  const RunCatalogue  runs(&runFolder);
  RunFolderFake       roomFolder;
  roomFolder.add("index.json", "[\"music-xmsmall.json\"]");
  roomFolder.add("README", "rooms");
  roomFolder.add(".hidden.json", roomNamed("Hidden"));
  roomFolder.add("music-xmsmall.json", roomNamed("Music and Smalltalk-76"));
  const RoomCatalogue rooms(&roomFolder, &runs);
  REQUIRE(rooms.size() == 1);
  CHECK(rooms.file(0) == "music-xmsmall.json");
}

TEST_CASE("RoomCatalogue leaves out a room that RoomJSON or Room refuses and keeps why, one problem a room, as RunCatalogue keeps the runs it cannot read") {
  const RunFolderFake runFolder = musicAndSmalltalkRuns();
  const RunCatalogue  runs(&runFolder);
  RunFolderFake       roomFolder;
  roomFolder.add("empty.json", "{\"name\": \"Empty\", \"machines\": []}");
  roomFolder.add("music-xmsmall.json", roomNamed("Music and Smalltalk-76"));
  roomFolder.add("nope.json", "{\"machines\": [{\"run\": \"nope\", \"label\": \"Nope\"}]}");
  const RoomCatalogue rooms(&roomFolder, &runs);
  REQUIRE(rooms.size() == 1);
  CHECK(rooms.file(0) == "music-xmsmall.json");
  REQUIRE(rooms.problems().size() == 2);
  CHECK(rooms.problems()[0].find("empty.json") != std::string::npos);
  CHECK(rooms.problems()[1] == "the room nope.json says machine 1's run \"nope\": it names a run, and there is no run nope.json");
}

TEST_CASE("RoomCatalogue of a folder it cannot list has no room and says why") {
  const RunFolderFake runFolder = musicAndSmalltalkRuns();
  const RunCatalogue  runs(&runFolder);
  RunFolderFake       roomFolder;
  roomFolder.failToList("no room folder rooms");
  const RoomCatalogue rooms(&roomFolder, &runs);
  CHECK(rooms.size() == 0);
  REQUIRE(rooms.problems().size() == 1);
  CHECK(rooms.problems()[0] == "no room folder rooms");
}
