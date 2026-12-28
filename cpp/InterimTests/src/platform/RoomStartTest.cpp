#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/StartFromScratch.hpp"
#include "running/StartFromSnapshot.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const std::string RESTRICTED = "restricted";
static const std::string TWO        = R"json({"name": "Two", "machines": [{"label": "101", "hostAddress": "101", "drive0": null}, {"label": "102", "hostAddress": "102", "drive0": null}]})json";
static const std::string PACKED     = R"json({"name": "Packed", "machines": [{"label": "None", "drive0": null}, {"label": "Pack", "drive0": "missing.dsk"}]})json";

TEST_CASE("StartFromScratch starts each Alto of a room at cycle 0, with the packs of its run from the restricted resources") {
  const PROMImagesFake   proms = AltoIIPROMImagesFake::running();
  const StartFromScratch start(RESTRICTED);
  std::ostringstream     out;
  MillisClockFake        clock;
  ConsoleSessionHost     host(&clock, out);
  RunSession             session = start.sessionOf(RoomJSON::read("two.json", TWO), 1, &proms, &host);
  CHECK(session.session()->cycles() == 0);
  CHECK(start.isFromScratch());
  CHECK_THROWS_WITH_AS(start.sessionOf(RoomJSON::read("packed.json", PACKED), 1, &proms, &host), "no disk pack image file restricted/missing.dsk", std::runtime_error);
}

TEST_CASE("StartFromSnapshot starts each Alto of a room where it was in the snapshot") {
  const PROMImagesFake         proms = AltoIIPROMImagesFake::running();
  const Room                   room  = RoomJSON::read("two.json", TWO);
  std::ostringstream           out;
  MillisClockFake              clock;
  ConsoleSessionHost           host(&clock, out);
  std::vector<MachineSnapshot> saved;
  for (int machine = 0; machine < room.size(); machine++) {
    RunSession session(room.machine(machine).run(), &proms, RESTRICTED, &host);
    session.session()->machine()->run(1000 * (machine + 1));
    saved.push_back(session.snapshot());
  }
  const StartFromSnapshot start((RoomSnapshot(saved)));
  CHECK_FALSE(start.isFromScratch());
  CHECK(start.sessionOf(room, 0, &proms, &host).session()->cycles() == 1000);
  CHECK(start.sessionOf(room, 1, &proms, &host).session()->cycles() == 2000);
}
