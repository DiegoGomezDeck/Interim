#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/RunSessions.hpp"
#include "session/InterimSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <string>
#include <vector>


static const std::string RESTRICTED = "restricted";
static const std::string TWO        = R"json({"name": "Two", "machines": [{"label": "101", "hostAddress": "101", "drive0": null}, {"label": "102", "hostAddress": "102", "drive0": null}]})json";

TEST_CASE("RunSessions gives the session of every Alto of a room, in its order") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Room           room  = RoomJSON::read("two.json", TWO);
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           first(room.machine(0).run(), &proms, RESTRICTED, &host);
  RunSession           second(room.machine(1).run(), &proms, RESTRICTED, &host);
  CHECK(RunSessions({ &first, &second }).sessions() == std::vector<InterimSession*>{ first.session(), second.session() });
}

TEST_CASE("RunSessions takes a snapshot of every Alto of a room, each where it is") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Room           room  = RoomJSON::read("two.json", TWO);
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           first(room.machine(0).run(), &proms, RESTRICTED, &host);
  RunSession           second(room.machine(1).run(), &proms, RESTRICTED, &host);
  first.session()->machine()->run(1000);
  second.session()->machine()->run(2000);
  const RoomSnapshot   taken = RunSessions({ &first, &second }).snapshot();
  RunSession           firstAgain(room.machine(0).run(), &proms, taken.machinesFor(room).at(0), &host);
  RunSession           secondAgain(room.machine(1).run(), &proms, taken.machinesFor(room).at(1), &host);
  CHECK(firstAgain.session()->cycles() == 1000);
  CHECK(secondAgain.session()->cycles() == 2000);
}
