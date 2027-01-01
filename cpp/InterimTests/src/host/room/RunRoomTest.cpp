#include "doctest.h"

#include "Room.hpp"
#include "Run.hpp"
#include "RunJSON.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "fakes/RunFolderFake.hpp"
#include "room/RunRoom.hpp"

#include <string>


static const std::string FILE_NAME = "diag.json";

static Room roomOf(const std::string& json) {
  RunFolderFake folder;
  folder.add(FILE_NAME, json);
  return RunRoom::of(&folder, RunJSON::read(FILE_NAME, json).onHostAddress(0123));
}

TEST_CASE("RunRoom is the room of one Alto of a run, as the run is now, with the snapshots its file names") {
  const Room room = roomOf(R"json({"name": "Diagnostics", "drive0": null, "ethernet": "udp", "snapshots": [{"label": "Ready", "file": "snapshots/ready.snapshot"}]})json");
  REQUIRE(room.size() == 1);
  CHECK(room.name() == "Diagnostics");
  CHECK(room.machine(0).run().hostAddress() == 0123);
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots().at(0).label() == "Ready");
}

TEST_CASE("RunRoom of a run whose file names no snapshots has none") {
  CHECK(roomOf(R"json({"name": "Diagnostics", "drive0": null})json").snapshots().empty());
}

TEST_CASE("RunRoom has the entry of the Encyclopedia that the file of its run names, if any") {
  CHECK(roomOf(R"json({"name": "Pygmalion", "entry": "pygmalion", "drive0": null})json").entry() == "pygmalion");
  CHECK(roomOf(R"json({"name": "Diagnostics", "drive0": null})json").entry().empty());
}

TEST_CASE("RunRoom proposes the setup that the file of its run has") {
  const Room room = roomOf(R"json({"name": "Diagnostics", "drive0": null, "setup": {"fansAndMotors": false}})json");
  CHECK(room.setup().areThoseOf(SetupValues().withSwitch(SetupSetting::FANS_AND_MOTORS, false)));
}
