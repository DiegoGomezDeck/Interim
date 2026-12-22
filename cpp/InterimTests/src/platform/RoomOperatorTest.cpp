#include "doctest.h"

#include "running/RoomOperator.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>


static const std::filesystem::path FOLDER = std::filesystem::temp_directory_path() / "InterimTests-RoomOperator";

static std::string write(const std::string& file, const std::string& text) {
  std::filesystem::create_directories(FOLDER);
  std::ofstream(FOLDER / file) << text;
  return (FOLDER / file).string();
}

static std::string complaintAbout(const std::vector<std::string>& arguments) {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(RoomOperator::run(arguments, out, err) != 0);
  CHECK(out.str() == "");
  return err.str();
}

TEST_CASE("RoomOperator tells how to use it, and fails, unless it is given the restricted resources, a room file and an operator script, and maybe a snapshot to start from") {
  CHECK(complaintAbout({FOLDER.string()}) == "Usage: room-operator <restricted> <room.json> <script> [<snapshot>]\n");
}

TEST_CASE("RoomOperator tells which file it cannot read, and fails") {
  CHECK(complaintAbout({FOLDER.string(), (FOLDER / "missing.json").string(), "x.operator"}) == "room-operator: cannot read " + (FOLDER / "missing.json").string() + "\n");
}

TEST_CASE("RoomOperator refuses a script that is no operator script, with its words, before it builds any Alto") {
  const std::string room = write("misdirected.room", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
  CHECK(complaintAbout({FOLDER.string(), room, write("bad.operator", "jump\n")}) == "room-operator: line 1 of the operator script, \"jump\", is no run, type, save or snapshot\n");
}

TEST_CASE("RoomOperator tells when the PROMs of an Alto of its room are not in the restricted resources") {
  const std::string room = write("promless.room", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
  CHECK(complaintAbout({FOLDER.string(), room, write("run.operator", "run 1\n")}).find("room-operator: no PROM image file ") == 0);
}

TEST_CASE("RoomOperator starts from the snapshot it is given in the restricted resources, and tells when it is not there, or the room is not the one it was made of") {
  const std::vector<MachineSnapshot> none;
  const std::string room   = write("reopened.room", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
  const std::string script = write("reopened.operator", "run 1\n");
  RoomSnapshot(none).writeTo((FOLDER / "none.snapshot").string());
  CHECK(complaintAbout({FOLDER.string(), room, script, "missing.snapshot"}) == "room-operator: no snapshot file " + (FOLDER / "missing.snapshot").string() + "\n");
  CHECK(complaintAbout({FOLDER.string(), room, script, "none.snapshot"}) == "room-operator: this snapshot has 0 Altos, and the room has 1 Alto\n");
}
