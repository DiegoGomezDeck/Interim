#include "doctest.h"

#include "platform/TemporaryFolder.hpp"
#include "running/RoomOperator.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <string>
#include <vector>


static std::string complaintAbout(const std::vector<std::string>& arguments) {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(RoomOperator::run(arguments, out, err) != 0);
  CHECK(out.str() == "");
  return err.str();
}

TEST_CASE("RoomOperator tells how to use it, and fails, unless it is given the restricted resources, a room file and an operator script, and maybe a snapshot to start from") {
  const TemporaryFolder folder;
  CHECK(complaintAbout({folder.path()}) == "Usage: room-operator <restricted> <room.json> <script> [<snapshot>]\n");
}

TEST_CASE("RoomOperator tells which file it cannot read, and fails") {
  const TemporaryFolder folder;
  CHECK(complaintAbout({folder.path(), folder.file("missing.json"), "x.operator"}) == "room-operator: cannot read " + folder.file("missing.json") + "\n");
}

TEST_CASE("RoomOperator refuses a script that is no operator script, with its words, before it builds any Alto") {
  const TemporaryFolder folder;
  const std::string     room = folder.write("misdirected.room", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
  CHECK(complaintAbout({folder.path(), room, folder.write("bad.operator", "jump\n")}) == "room-operator: line 1 of the operator script, \"jump\", is no run, type, save, snapshot, picture or await\n");
}

TEST_CASE("RoomOperator tells when the PROMs of an Alto of its room are not in the restricted resources") {
  const TemporaryFolder folder;
  const std::string     room = folder.write("promless.room", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
  CHECK(complaintAbout({folder.path(), room, folder.write("run.operator", "run 1\n")}).find("room-operator: no PROM image file ") == 0);
}

TEST_CASE("RoomOperator starts from the snapshot it is given in the restricted resources, and tells when it is not there, or the room is not the one it was made of") {
  const TemporaryFolder              folder;
  const std::vector<MachineSnapshot> none;
  const std::string                  room   = folder.write("reopened.room", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
  const std::string                  script = folder.write("reopened.operator", "run 1\n");
  RoomSnapshot(none).writeTo(folder.file("none.snapshot"));
  CHECK(complaintAbout({folder.path(), room, script, "missing.snapshot"}) == "room-operator: no snapshot file " + folder.file("missing.snapshot") + "\n");
  CHECK(complaintAbout({folder.path(), room, script, "none.snapshot"}) == "room-operator: this snapshot has 0 Altos, and the room has 1 Alto\n");
}
