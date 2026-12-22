#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RunJSON.hpp"
#include "fakes/ResourceFilesFake.hpp"

#include <string>
#include <vector>


static const std::string MUSIC     = "\"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}";
static const std::string GAMES     = "\"screenshot\": \"screenshots/games.png\", \"drive0\": \"contralto2/Disks/games.dsk\"}";
static const std::string SMALLTALK = "\"drive0\": \"contralto2/Disks/xmsmall.dsk\"}";

static Room roomOf(const std::string& machines) {
  return RoomJSON::read("room.json", "{\"machines\": [" + machines + "]}");
}

static Room musicAndSmalltalk() {
  return roomOf("{\"label\": \"Alto I\", " + MUSIC + ", {\"label\": \"Alto II XM\", " + SMALLTALK);
}

static Room maze() {
  return RoomJSON::read("maze.json", "{\"screenshot\": \"screenshots/network-maze-war.png\", \"machines\": [{\"label\": \"101\", " + GAMES + "]}");
}

static Room smalltalkAlone() {
  return Room(RunJSON::read("xmsmall.json", "{\"name\": \"Executive and Smalltalk-76\", \"help\": \"Type `?`\", \"backgroundColor\": \"#24483e\", " + SMALLTALK));
}

TEST_CASE("Room of a run is a room of one Alto, that run, with the run's name and description, and the run's name as its label") {
  const Room room = smalltalkAlone();
  REQUIRE(room.size() == 1);
  CHECK(room.name() == "Executive and Smalltalk-76");
  CHECK(room.description().empty());
  CHECK(room.machine(0).label() == "Executive and Smalltalk-76");
  CHECK(room.machine(0).run().file() == "xmsmall.json");
}

TEST_CASE("Room of a run has the background of the run") {
  CHECK(smalltalkAlone().background().color() == "#24483e");
}

TEST_CASE("Room of a run has no help of its own, as the run shows its help") {
  CHECK(smalltalkAlone().help().empty());
}

TEST_CASE("Room shows its own screenshot, and a room that says none, or a room of a run, the screenshot of its first machine, as the iOS app's list showed every room") {
  CHECK(maze().screenshot() == "screenshots/network-maze-war.png");
  CHECK(roomOf("{\"label\": \"One\", " + GAMES + ", {\"label\": \"Two\", " + MUSIC).screenshot() == "screenshots/games.png");
  CHECK(roomOf("{\"label\": \"One\", " + MUSIC + ", {\"label\": \"Two\", " + GAMES).screenshot().empty());
  CHECK(Room(RunJSON::read("games.json", "{" + GAMES)).screenshot() == "screenshots/games.png");
}

TEST_CASE("Room has its screenshot when the restricted resources have it, and finds it there, as a run its own") {
  ResourceFilesFake files;
  files.add("/app/restricted/screenshots/games.png");
  CHECK_FALSE(maze().hasScreenshotIn("/app/restricted", &files));
  files.add("/app/restricted/screenshots/network-maze-war.png");
  CHECK(maze().hasScreenshotIn("/app/restricted", &files));
  CHECK(maze().screenshotIn("/app/restricted") == "/app/restricted/screenshots/network-maze-war.png");
  CHECK(maze().screenshotIn("/app/restricted/") == "/app/restricted/screenshots/network-maze-war.png");
  CHECK_FALSE(roomOf("{\"label\": \"One\", " + MUSIC).hasScreenshotIn("/app/restricted", &files));
}

TEST_CASE("Room names once each pack of its machines' runs that the restricted resources lack") {
  const Room        room = roomOf("{\"label\": \"One\", " + SMALLTALK + ", {\"label\": \"Two\", " + MUSIC + ", {\"label\": \"Three\", " + SMALLTALK);
  ResourceFilesFake files;
  CHECK(room.missingPacksIn("/app/restricted", &files) == std::vector<std::string>({"contralto2/Disks/xmsmall.dsk", "contralto2/Disks/music.dsk"}));
  files.add("/app/restricted/contralto2/Disks/xmsmall.dsk");
  CHECK(room.missingPacksIn("/app/restricted", &files) == std::vector<std::string>({"contralto2/Disks/music.dsk"}));
}

TEST_CASE("Room is available when the packs of every one of its machines' runs are in the restricted resources, and unavailable when one is missing, as the iOS app's list greys it") {
  const Room        room = musicAndSmalltalk();
  ResourceFilesFake files;
  files.add("/app/restricted/contralto2/Disks/xmsmall.dsk");
  CHECK_FALSE(room.isAvailableIn("/app/restricted", &files));
  files.add("/app/restricted/contralto2/Disks/music.dsk");
  CHECK(room.isAvailableIn("/app/restricted", &files));
}

TEST_CASE("Room of a run has its one machine off any room cable") {
  CHECK_FALSE(smalltalkAlone().machine(0).isOnTheRoomCable());
}

TEST_CASE("Room gives each machine off the room's cable a lane of its own, so it may run on its own thread, in the room's order") {
  const Room                   room  = musicAndSmalltalk();
  const std::vector<RoomLane>& lanes = room.lanes();
  REQUIRE(lanes.size() == 2);
  REQUIRE(lanes[0].size() == 1);
  CHECK(lanes[0].machine(0) == 0);
  REQUIRE(lanes[1].size() == 1);
  CHECK(lanes[1].machine(0) == 1);
}

TEST_CASE("Room puts the machines on the room's cable in one lane, where the first of them is, as they take turns on one thread") {
  const Room                   room  = roomOf("{\"label\": \"Alone\", " + MUSIC + ", {\"label\": \"One\", \"hostAddress\": \"2\", " + SMALLTALK + ", "
                                              "{\"label\": \"Also alone\", " + MUSIC + ", {\"label\": \"Two\", \"hostAddress\": \"3\", " + SMALLTALK);
  const std::vector<RoomLane>& lanes = room.lanes();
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
  const Room                   room  = roomOf("{\"label\": \"Alone\", " + MUSIC + ", {\"label\": \"One\", \"hostAddress\": \"2\", " + SMALLTALK + ", "
                                              "{\"label\": \"Two\", \"hostAddress\": \"3\", " + SMALLTALK);
  const std::vector<RoomLane>& lanes = room.lanes();
  REQUIRE(lanes.size() == 2);
  CHECK_FALSE(lanes[0].isOnTheRoomCable());
  CHECK(lanes[1].isOnTheRoomCable());
}

TEST_CASE("Room of a run has one lane, its one machine") {
  const Room                   room  = smalltalkAlone();
  const std::vector<RoomLane>& lanes = room.lanes();
  REQUIRE(lanes.size() == 1);
  REQUIRE(lanes[0].size() == 1);
  CHECK(lanes[0].machine(0) == 0);
  CHECK_FALSE(lanes[0].isOnTheRoomCable());
}

TEST_CASE("Room with the snapshots of a run is the same room, which names them") {
  const Room alone = smalltalkAlone();
  const Room room  = alone.withSnapshots(std::vector<NamedSnapshot>({ NamedSnapshot("Started", "snapshots/started.snapshot", "") }));
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/started.snapshot");
  CHECK(room.name() == "Executive and Smalltalk-76");
  CHECK(room.background().color() == "#24483e");
  REQUIRE(room.size() == 1);
  CHECK(room.machine(0).label() == "Executive and Smalltalk-76");
  CHECK(room.machine(0).run().file() == "xmsmall.json");
  CHECK_FALSE(room.machine(0).isOnTheRoomCable());
  CHECK(alone.snapshots().empty());
}

static Room threeSnapshots() {
  return RoomJSON::read("room.json", "{\"snapshots\": [{\"label\": \"One\", \"file\": \"snapshots/one.snapshot\"}, {\"label\": \"Two\", \"file\": \"snapshots/two.snapshot\"}, "
                                     "{\"label\": \"Three\", \"file\": \"snapshots/three.snapshot\"}], \"machines\": [{\"label\": \"Alto\", " + SMALLTALK + "]}");
}

TEST_CASE("Room offers, in its order, the snapshots that are in the restricted resources, and none of those that are not, as in a clone of the repository") {
  const Room        room = threeSnapshots();
  ResourceFilesFake files;
  CHECK(room.snapshotsIn("/app/restricted", &files).empty());
  files.add("/app/restricted/snapshots/three.snapshot");
  files.add("/app/restricted/snapshots/one.snapshot");
  const std::vector<NamedSnapshot> offered = room.snapshotsIn("/app/restricted", &files);
  REQUIRE(offered.size() == 2);
  CHECK(offered[0].label() == "One");
  CHECK(offered[1].label() == "Three");
}

TEST_CASE("Room is available by its packs alone: a snapshot that is there does not make up for a missing pack, nor a missing snapshot take from it") {
  const Room        room = threeSnapshots();
  ResourceFilesFake files;
  files.add("/app/restricted/snapshots/one.snapshot");
  CHECK_FALSE(room.isAvailableIn("/app/restricted", &files));
  files.add("/app/restricted/contralto2/Disks/xmsmall.dsk");
  CHECK(room.isAvailableIn("/app/restricted", &files));
}
