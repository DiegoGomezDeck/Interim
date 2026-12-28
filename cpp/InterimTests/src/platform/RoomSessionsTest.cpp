#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RoomSessions.hpp"
#include "running/RunSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const std::string RESTRICTED = "restricted";
static const std::string TWO        = R"json({"name": "Two", "machines": [{"label": "101", "hostAddress": "101", "drive0": null}, {"label": "102", "hostAddress": "102", "drive0": null}]})json";

TEST_CASE("RoomSessions gives the Altos of a room, in its order, to who focuses them, to who steps them and to who runs them on its cable") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Room           room  = RoomJSON::read("two.json", TWO);
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           first(room.machine(0).run(), &proms, RESTRICTED, &host);
  RunSession           second(room.machine(1).run(), &proms, RESTRICTED, &host);
  const RoomSessions   sessions({ &first, &second });
  CHECK(sessions.focusable() == std::vector<FocusableMachine*>{ first.session(), second.session() });
  CHECK(sessions.stepped() == std::vector<SteppedMachine*>{ first.session(), second.session() });
  CHECK(sessions.cycled() == std::vector<CycledMachine*>{ first.session(), second.session() });
}

TEST_CASE("RoomSessions tells which Alto of a room halted, and that one turned off did not") {
  const PROMImagesFake  running  = AltoIIPROMImagesFake::running();
  const PROMImagesFake  refusing = AltoIIPROMImagesFake::refusing();
  const Room            room     = RoomJSON::read("two.json", TWO);
  RefusingFunctionsFake unknown;
  std::ostringstream    out;
  MillisClockFake       clock;
  ConsoleSessionHost    host(&clock, out);
  RunSession            off(room.machine(0).run(), &running, RESTRICTED, &host);
  RunSession            halting(room.machine(1).run(), &refusing, RESTRICTED, &host);
  const RoomSessions    sessions({ &off, &halting });
  off.session()->powerOff();
  CHECK_FALSE(sessions.haltedOne().has_value());
  CHECK_NOTHROW(sessions.requireNoneHalted(room));
  halting.session()->machine()->connect(Task::EMULATOR, &unknown);
  halting.session()->machine()->run(1);
  CHECK(sessions.haltedOne() == 1);
  CHECK_THROWS_WITH_AS(sessions.requireNoneHalted(room), "102 has halted", std::runtime_error);
}

TEST_CASE("RoomSessions takes a snapshot of every Alto of a room, each where it is") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Room           room  = RoomJSON::read("two.json", TWO);
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           first(room.machine(0).run(), &proms, RESTRICTED, &host);
  RunSession           second(room.machine(1).run(), &proms, RESTRICTED, &host);
  first.session()->machine()->run(1000);
  second.session()->machine()->run(2000);
  const RoomSnapshot   taken = RoomSessions({ &first, &second }).snapshot();
  RunSession           firstAgain(room.machine(0).run(), &proms, taken.machinesFor(room).at(0), &host);
  RunSession           secondAgain(room.machine(1).run(), &proms, taken.machinesFor(room).at(1), &host);
  CHECK(firstAgain.session()->cycles() == 1000);
  CHECK(secondAgain.session()->cycles() == 2000);
}
