#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RoomOperator.hpp"
#include "running/RunSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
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

static const std::string ONE = R"json({"machines": [{"label": "One", "drive0": null}]})json";

static RoomSnapshot withItsAltoHalted() {
  const PROMImagesFake  proms = AltoIIPROMImagesFake::refusing();
  RefusingFunctionsFake unknown;
  std::ostringstream    out;
  MillisClockFake       clock;
  ConsoleSessionHost    host(&clock, out);
  RunSession            session(RoomJSON::read("one.json", ONE).machine(0).run(), &proms, "resources/restricted", &host);
  session.session()->machine()->connect(Task::EMULATOR, &unknown);
  session.session()->machine()->run(1);
  REQUIRE(session.session()->isHalted());
  return RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() });
}

TEST_CASE("RoomOperator saves no snapshot of a room with an Alto that halted, as the web page and the iOS app do not, and says which one") {
  const TemporaryFolder folder;
  const std::string     room   = folder.write("halted.room", ONE);
  const std::string     script = folder.write("halted.operator", "snapshot again.snapshot\n");
  std::ostringstream    out;
  std::ostringstream    err;
  withItsAltoHalted().writeTo(folder.file("halted.snapshot"));
  CHECK(RoomOperator::run({folder.path(), room, script, "halted.snapshot"}, out, err) != 0);
  CHECK(err.str() == "room-operator: One has halted\n");
  CHECK_FALSE(std::filesystem::exists(folder.file("again.snapshot")));
}
