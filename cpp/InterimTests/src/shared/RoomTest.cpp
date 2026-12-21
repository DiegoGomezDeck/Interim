#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "fakes/ResourceFilesFake.hpp"
#include "fakes/RunFolderFake.hpp"

#include <stdexcept>
#include <string>


static RunFolderFake musicAndSmalltalkRuns() {
  RunFolderFake folder;
  folder.add("music.json", "{\"name\": \"Smalltalk-72 Music System\", \"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}");
  folder.add("xmsmall.json", "{\"name\": \"Executive and Smalltalk-76\", \"drive0\": \"contralto2/Disks/xmsmall.dsk\"}");
  return folder;
}

static const std::string MUSIC_AND_SMALLTALK = "{\"name\": \"Two Altos\", \"description\": \"Side by side\", "
                                               "\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"run\": \"xmsmall\", \"label\": \"Alto II XM\"}]}";

TEST_CASE("Room gives each machine of its plan the run of the catalogue it names, in the plan's order, with its label") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK), &catalogue);
  REQUIRE(room.size() == 2);
  CHECK(room.machine(0).label() == "Alto I");
  CHECK(room.machine(0).run().file() == "music.json");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(1).label() == "Alto II XM");
  CHECK(room.machine(1).run().file() == "xmsmall.json");
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/xmsmall.dsk");
}

TEST_CASE("Room keeps the name and description of its plan") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK), &catalogue);
  CHECK(room.name() == "Two Altos");
  CHECK(room.description() == "Side by side");
}

TEST_CASE("Room puts a machine that says a hostAddress on it, and one that says none on its run's") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"xmsmall\", \"label\": \"One\", \"hostAddress\": \"2\"}, "
                                                                     "{\"run\": \"xmsmall\", \"label\": \"Two\"}]}"), &catalogue);
  CHECK(room.machine(0).run().hostAddress() == 02);
  CHECK(room.machine(1).run().hostAddress() == 042);
}

TEST_CASE("Room refuses a machine on a run the catalogue does not have, in the words of RunJSON") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  CHECK_THROWS_WITH_AS(Room::of(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"run\": \"nope\", \"label\": \"Alto II\"}]}"), &catalogue),
                       "the room x.json says machine 2's run \"nope\": it names a run, and there is no run nope.json", std::invalid_argument);
}

TEST_CASE("Room of a run is a room of one Alto, that run, with the run's name and description, and the run's name as its label") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room(catalogue.runOfFile("xmsmall.json"));
  REQUIRE(room.size() == 1);
  CHECK(room.name() == "Executive and Smalltalk-76");
  CHECK(room.description().empty());
  CHECK(room.machine(0).label() == "Executive and Smalltalk-76");
  CHECK(room.machine(0).run().file() == "xmsmall.json");
}

TEST_CASE("Room is available when the packs of every one of its machines' runs are in the restricted resources, and unavailable when one is missing, as the iOS app's list greys it") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK), &catalogue);
  ResourceFilesFake   files;
  files.add("/app/restricted/contralto2/Disks/xmsmall.dsk");
  CHECK_FALSE(room.isAvailableIn("/app/restricted", &files));
  files.add("/app/restricted/contralto2/Disks/music.dsk");
  CHECK(room.isAvailableIn("/app/restricted", &files));
}
