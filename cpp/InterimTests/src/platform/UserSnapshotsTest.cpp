#include "doctest.h"

#include "NamedSnapshot.hpp"
#include "platform/TemporaryFolder.hpp"
#include "snapshots/MachineSnapshot.hpp"
#include "snapshots/RoomSnapshot.hpp"
#include "snapshots/UserSnapshots.hpp"

#include <stdexcept>
#include <string>
#include <vector>


static const std::string DEMO = "rooms/time-server.json";

static RoomSnapshot emptyRoom() {
  return RoomSnapshot(std::vector<MachineSnapshot>());
}

static std::vector<std::string> labelsOf(const UserSnapshots& snapshots) {
  std::vector<std::string> labels;
  for (const NamedSnapshot& snapshot : snapshots.all()) {
    labels.push_back(snapshot.label());
  }
  return labels;
}

static std::vector<std::string> labels(const std::vector<std::string>& expected) {
  return expected;
}

TEST_CASE("UserSnapshots of a demo with nothing saved are none") {
  const TemporaryFolder folder;
  CHECK(UserSnapshots(folder.path(), DEMO).all().empty());
}

TEST_CASE("UserSnapshots keeps what the user saves of a demo under its label, with no help, in a file that opens") {
  const TemporaryFolder folder;
  UserSnapshots(folder.path(), DEMO).save("Gateway ready", emptyRoom());
  const UserSnapshots snapshots(folder.path(), DEMO);
  REQUIRE(snapshots.all().size() == 1);
  const NamedSnapshot saved(snapshots.all().at(0));
  CHECK(saved.label() == "Gateway ready");
  CHECK(saved.help() == "");
  CHECK(RoomSnapshot(saved.fileIn(snapshots.folder())).bytes() == emptyRoom().bytes());
}

TEST_CASE("UserSnapshots of one demo are not those of another, nor those of the room those of the run of the same name") {
  const TemporaryFolder folder;
  UserSnapshots(folder.path(), DEMO).save("Ready", emptyRoom());
  CHECK(UserSnapshots(folder.path(), "rooms/network-trek.json").all().empty());
  CHECK(UserSnapshots(folder.path(), "runs/time-server.json").all().empty());
}

TEST_CASE("UserSnapshots are sorted by label") {
  const TemporaryFolder folder;
  const UserSnapshots   snapshots(folder.path(), DEMO);
  snapshots.save("2026-12-23 12.05", emptyRoom());
  snapshots.save("2026-12-23 09.30", emptyRoom());
  CHECK(labelsOf(snapshots) == labels({ "2026-12-23 09.30", "2026-12-23 12.05" }));
}

TEST_CASE("UserSnapshots never writes over a snapshot: a label already there gets a number") {
  const TemporaryFolder folder;
  const UserSnapshots   snapshots(folder.path(), DEMO);
  snapshots.save("Ready", emptyRoom());
  snapshots.save("Ready", emptyRoom());
  snapshots.save("Ready", emptyRoom());
  CHECK(labelsOf(snapshots) == labels({ "Ready", "Ready 2", "Ready 3" }));
}

TEST_CASE("UserSnapshots saves any label in the folder of its demo: what a file name cannot have becomes -, and a label with nothing is Snapshot") {
  const TemporaryFolder folder;
  const UserSnapshots   snapshots(folder.path(), DEMO);
  snapshots.save("../12:30/x", emptyRoom());
  snapshots.save("  ", emptyRoom());
  CHECK(labelsOf(snapshots) == labels({ "-.-12-30-x", "Snapshot" }));
}

TEST_CASE("UserSnapshots removes the one it is told, and tells when it is not there") {
  const TemporaryFolder folder;
  const UserSnapshots   snapshots(folder.path(), DEMO);
  snapshots.save("One", emptyRoom());
  snapshots.save("Two", emptyRoom());
  REQUIRE(snapshots.all().size() == 2);
  const NamedSnapshot one(snapshots.all().at(0));
  snapshots.remove(one);
  CHECK(labelsOf(snapshots) == labels({ "Two" }));
  CHECK_THROWS_WITH_AS(snapshots.remove(one), "there is no snapshot One", std::runtime_error);
}

TEST_CASE("UserSnapshots leaves out the files of its folder that are no snapshots") {
  const TemporaryFolder folder;
  const UserSnapshots   snapshots(folder.path(), DEMO);
  snapshots.save("Ready", emptyRoom());
  folder.write("rooms/time-server/notes.txt", "notes");
  folder.write("rooms/time-server/.snapshot", "hidden");
  CHECK(labelsOf(snapshots) == labels({ "Ready" }));
}
