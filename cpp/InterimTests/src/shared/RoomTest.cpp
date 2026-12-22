#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RunCatalogue.hpp"
#include "RunJSON.hpp"
#include "fakes/ResourceFilesFake.hpp"
#include "fakes/RunFolderFake.hpp"

#include <stdexcept>
#include <string>
#include <vector>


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

TEST_CASE("Room gives every machine the background of its plan, over the one of the machine's run") {
  RunFolderFake folder;
  folder.add("green.json", "{\"backgroundColor\": \"#24483e\", \"backgroundCredit\": \"Green\", \"drive0\": null}");
  const RunCatalogue catalogue(&folder);
  const Room         paper = Room::of(RoomJSON::read("paper.json", "{\"backgroundColor\": \"#f3ead2\", \"machines\": [{\"run\": \"green\", \"label\": \"One\"}, {\"run\": \"green\", \"label\": \"Two\"}]}"), &catalogue);
  CHECK(paper.background().color() == "#f3ead2");
  CHECK(paper.machine(0).run().background().color() == "#f3ead2");
  CHECK(paper.machine(1).run().background().color() == "#f3ead2");
  CHECK(paper.machine(1).run().background().credit().empty());
}

TEST_CASE("Room that says no background has none, whatever its runs say") {
  RunFolderFake folder;
  folder.add("green.json", "{\"backgroundColor\": \"#24483e\", \"drive0\": null}");
  const RunCatalogue catalogue(&folder);
  const Room         room = Room::of(RoomJSON::read("plain.json", "{\"machines\": [{\"run\": \"green\", \"label\": \"One\"}]}"), &catalogue);
  CHECK_FALSE(room.background().hasColor());
  CHECK_FALSE(room.machine(0).run().background().hasColor());
}

TEST_CASE("Room of one run has the background of the run") {
  CHECK(Room(RunJSON::read("green.json", "{\"backgroundColor\": \"#24483e\", \"drive0\": null}")).background().color() == "#24483e");
}

TEST_CASE("Room keeps the help of its plan, and a room of a run has none of its own, as the run shows its help") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  CHECK(Room::of(RoomJSON::read("two.json", "{\"help\": \"Click an Alto\", \"machines\": [{\"run\": \"xmsmall\", \"label\": \"One\"}]}"), &catalogue).help() == "Click an Alto");
  CHECK(Room(catalogue.run(0)).help().empty());
}

TEST_CASE("Room shows the screenshot of its plan, and a room that says none, or a room of a run, the screenshot of its first machine's run, as the iOS app's list showed every room") {
  RunFolderFake folder;
  folder.add("games.json", "{\"name\": \"Games\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"contralto2/Disks/games.dsk\"}");
  folder.add("music.json", "{\"name\": \"Music\", \"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}");
  const RunCatalogue catalogue(&folder);
  CHECK(Room::of(RoomJSON::read("maze.json", "{\"screenshot\": \"screenshots/network-maze-war.png\", \"machines\": [{\"run\": \"games\", \"label\": \"101\"}]}"), &catalogue).screenshot()
        == "screenshots/network-maze-war.png");
  CHECK(Room::of(RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"games\", \"label\": \"One\"}, {\"run\": \"music\", \"label\": \"Two\"}]}"), &catalogue).screenshot()
        == "screenshots/games.png");
  CHECK(Room::of(RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"One\"}, {\"run\": \"games\", \"label\": \"Two\"}]}"), &catalogue).screenshot().empty());
  CHECK(Room(catalogue.runOfFile("games.json")).screenshot() == "screenshots/games.png");
}

TEST_CASE("Room has its screenshot when the restricted resources have it, and finds it there, as a run its own") {
  RunFolderFake folder;
  folder.add("games.json", "{\"name\": \"Games\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"contralto2/Disks/games.dsk\"}");
  folder.add("music.json", "{\"name\": \"Music\", \"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}");
  const RunCatalogue catalogue(&folder);
  const Room         maze       = Room::of(RoomJSON::read("maze.json", "{\"screenshot\": \"screenshots/network-maze-war.png\", \"machines\": [{\"run\": \"games\", \"label\": \"101\"}]}"), &catalogue);
  const Room         unpictured = Room::of(RoomJSON::read("music.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"One\"}]}"), &catalogue);
  ResourceFilesFake  files;
  files.add("/app/restricted/screenshots/games.png");
  CHECK_FALSE(maze.hasScreenshotIn("/app/restricted", &files));
  files.add("/app/restricted/screenshots/network-maze-war.png");
  CHECK(maze.hasScreenshotIn("/app/restricted", &files));
  CHECK(maze.screenshotIn("/app/restricted") == "/app/restricted/screenshots/network-maze-war.png");
  CHECK(maze.screenshotIn("/app/restricted/") == "/app/restricted/screenshots/network-maze-war.png");
  CHECK_FALSE(unpictured.hasScreenshotIn("/app/restricted", &files));
}

TEST_CASE("Room gives a machine that gives help or commands its run with them instead of the run's, and one that gives none its run's") {
  RunFolderFake folder;
  folder.add("diag.json", "{\"name\": \"Diagnostics\", \"help\": \"Type `Bravo`\", \"commands\": [{\"label\": \"Bravo\", \"text\": \"Bravo\"}], \"drive0\": \"contralto2/Disks/diag.dsk\"}");
  const RunCatalogue catalogue(&folder);
  const Room         room = Room::of(RoomJSON::read("two.json", "{\"backgroundColor\": \"#336699\", \"backgroundImage\": \"backgrounds/parc.jpg\", "
                                                              "\"machines\": [{\"run\": \"diag\", \"label\": \"101\", \"help\": \"Retrieve DIAG.CM\", "
                                                              "\"commands\": [{\"label\": \"Start FTP\", \"text\": \"Ftp\"}]}, "
                                                              "{\"run\": \"diag\", \"label\": \"102\", \"commands\": []}, "
                                                              "{\"run\": \"diag\", \"label\": \"103\"}]}"), &catalogue);
  CHECK(room.machine(0).run().help() == "Retrieve DIAG.CM");
  REQUIRE(room.machine(0).run().commands().size() == 1);
  CHECK(room.machine(0).run().commands()[0].label() == "Start FTP");
  CHECK(room.machine(0).run().name() == "Diagnostics");
  CHECK(room.machine(0).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(0).run().background().color() == "#336699");
  CHECK(room.machine(0).run().background().image() == "backgrounds/parc.jpg");
  CHECK(room.machine(1).run().help() == "Type `Bravo`");
  CHECK(room.machine(1).run().commands().empty());
  CHECK(room.machine(2).run().help() == "Type `Bravo`");
  REQUIRE(room.machine(2).run().commands().size() == 1);
  CHECK(room.machine(2).run().commands()[0].label() == "Bravo");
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

TEST_CASE("Room names once each pack of its machines' runs that the restricted resources lack") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("three.json", "{\"machines\": [{\"run\": \"xmsmall\", \"label\": \"One\"}, {\"run\": \"music\", \"label\": \"Two\"}, "
                                                                       "{\"run\": \"xmsmall\", \"label\": \"Three\"}]}"), &catalogue);
  ResourceFilesFake   files;
  CHECK(room.missingPacksIn("/app/restricted", &files) == std::vector<std::string>({"contralto2/Disks/xmsmall.dsk", "contralto2/Disks/music.dsk"}));
  files.add("/app/restricted/contralto2/Disks/xmsmall.dsk");
  CHECK(room.missingPacksIn("/app/restricted", &files) == std::vector<std::string>({"contralto2/Disks/music.dsk"}));
}

TEST_CASE("Room puts a machine that says a hostAddress on the room's cable, and one that says none off it") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"xmsmall\", \"label\": \"One\", \"hostAddress\": \"2\"}, "
                                                                     "{\"run\": \"xmsmall\", \"label\": \"Two\"}]}"), &catalogue);
  CHECK(room.machine(0).isOnTheRoomCable());
  CHECK_FALSE(room.machine(1).isOnTheRoomCable());
}

TEST_CASE("Room refuses two machines on its cable at one hostAddress, in the words of RoomJSON, as each Alto on a cable has a host address of its own") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  CHECK_THROWS_WITH_AS(Room::of(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"xmsmall\", \"label\": \"One\", \"hostAddress\": \"2\"}, "
                                                         "{\"run\": \"music\", \"label\": \"Alone\"}, "
                                                         "{\"run\": \"xmsmall\", \"label\": \"Two\", \"hostAddress\": \"02\"}]}"), &catalogue),
                       "the room x.json says machine 3's hostAddress \"2\", which machine 1 has: each Alto on the room's cable has a host address of its own", std::invalid_argument);
}

TEST_CASE("Room lets a machine off its cable be on the host address of one on it, as only the cable needs them apart") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room      = Room::of(RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"xmsmall\", \"label\": \"One\", \"hostAddress\": \"42\"}, "
                                                                     "{\"run\": \"xmsmall\", \"label\": \"Two\"}]}"), &catalogue);
  CHECK(room.machine(0).run().hostAddress() == room.machine(1).run().hostAddress());
}

TEST_CASE("Room of a run has its one machine off any room cable") {
  const RunFolderFake folder    = musicAndSmalltalkRuns();
  const RunCatalogue  catalogue(&folder);
  const Room          room(catalogue.runOfFile("xmsmall.json"));
  CHECK_FALSE(room.machine(0).isOnTheRoomCable());
}

TEST_CASE("Room gives each machine off the room's cable a lane of its own, so it may run on its own thread, in the room's order") {
  const RunFolderFake          folder    = musicAndSmalltalkRuns();
  const RunCatalogue           catalogue(&folder);
  const Room                   room      = Room::of(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK), &catalogue);
  const std::vector<RoomLane>& lanes     = room.lanes();
  REQUIRE(lanes.size() == 2);
  REQUIRE(lanes[0].size() == 1);
  CHECK(lanes[0].machine(0) == 0);
  REQUIRE(lanes[1].size() == 1);
  CHECK(lanes[1].machine(0) == 1);
}

TEST_CASE("Room puts the machines on the room's cable in one lane, where the first of them is, as they take turns on one thread") {
  const RunFolderFake          folder    = musicAndSmalltalkRuns();
  const RunCatalogue           catalogue(&folder);
  const Room                   room      = Room::of(RoomJSON::read("three.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alone\"}, "
                                                                                 "{\"run\": \"xmsmall\", \"label\": \"One\", \"hostAddress\": \"2\"}, "
                                                                                 "{\"run\": \"music\", \"label\": \"Also alone\"}, "
                                                                                 "{\"run\": \"xmsmall\", \"label\": \"Two\", \"hostAddress\": \"3\"}]}"), &catalogue);
  const std::vector<RoomLane>& lanes     = room.lanes();
  REQUIRE(lanes.size() == 3);
  REQUIRE(lanes[0].size() == 1);
  CHECK(lanes[0].machine(0) == 0);
  REQUIRE(lanes[1].size() == 2);
  CHECK(lanes[1].machine(0) == 1);
  CHECK(lanes[1].machine(1) == 3);
  REQUIRE(lanes[2].size() == 1);
  CHECK(lanes[2].machine(0) == 2);
}

TEST_CASE("Room says which of its lanes is the room's cable, the lane of the machines that say a hostAddress") {
  const RunFolderFake          folder    = musicAndSmalltalkRuns();
  const RunCatalogue           catalogue(&folder);
  const Room                   room      = Room::of(RoomJSON::read("three.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alone\"}, "
                                                                                 "{\"run\": \"xmsmall\", \"label\": \"One\", \"hostAddress\": \"2\"}, "
                                                                                 "{\"run\": \"xmsmall\", \"label\": \"Two\", \"hostAddress\": \"3\"}]}"), &catalogue);
  const std::vector<RoomLane>& lanes     = room.lanes();
  REQUIRE(lanes.size() == 2);
  CHECK_FALSE(lanes[0].isOnTheRoomCable());
  CHECK(lanes[1].isOnTheRoomCable());
}

TEST_CASE("Room of a run has one lane, its one machine") {
  const RunFolderFake          folder    = musicAndSmalltalkRuns();
  const RunCatalogue           catalogue(&folder);
  const Room                   room(catalogue.runOfFile("xmsmall.json"));
  const std::vector<RoomLane>& lanes     = room.lanes();
  REQUIRE(lanes.size() == 1);
  REQUIRE(lanes[0].size() == 1);
  CHECK(lanes[0].machine(0) == 0);
  CHECK_FALSE(lanes[0].isOnTheRoomCable());
}
