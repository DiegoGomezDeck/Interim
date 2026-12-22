#include "doctest.h"

#include "running/RoomOperator.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>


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

TEST_CASE("RoomOperator tells how to use it, and fails, unless it is given the restricted resources, the folder of the runs, a room file and an operator script") {
  CHECK(complaintAbout({FOLDER.string()}) == "Usage: room-operator <restricted> <runs> <room.json> <script>\n");
}

TEST_CASE("RoomOperator tells which file it cannot read, and fails") {
  CHECK(complaintAbout({FOLDER.string(), FOLDER.string(), (FOLDER / "missing.json").string(), "x.operator"}) == "room-operator: cannot read " + (FOLDER / "missing.json").string() + "\n");
}

TEST_CASE("RoomOperator refuses a script that is no operator script, with its words, before it builds any Alto") {
  write("misdirected.json", "{\"drive0\": null}");
  const std::string room = write("misdirected.room", "{\"machines\": [{\"run\": \"misdirected\", \"label\": \"One\"}]}");
  CHECK(complaintAbout({FOLDER.string(), FOLDER.string(), room, write("bad.operator", "jump\n")}) == "room-operator: line 1 of the operator script, \"jump\", is no run, type or save\n");
}

TEST_CASE("RoomOperator tells when the PROMs of an Alto of its room are not in the restricted resources") {
  write("promless.json", "{\"drive0\": null}");
  const std::string room = write("promless.room", "{\"machines\": [{\"run\": \"promless\", \"label\": \"One\"}]}");
  CHECK(complaintAbout({FOLDER.string(), FOLDER.string(), room, write("run.operator", "run 1\n")}).find("room-operator: no PROM image file ") == 0);
}
