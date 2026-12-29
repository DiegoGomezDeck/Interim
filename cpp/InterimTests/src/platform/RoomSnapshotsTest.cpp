#include "doctest.h"

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/RunningRoomRig.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/StartFromSnapshot.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <stdexcept>


TEST_CASE("RoomSnapshots takes a snapshot from which every Alto goes on where it was") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  const RoomSnapshot taken = rig.snapshots.take();
  REQUIRE(taken.refusalFor(rig.plan) == "");
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  ConsoleSessionHost   host(&rig.host, out);
  RunSession           again = StartFromSnapshot(taken).sessionOf(rig.plan, 1, &proms, &host);
  CHECK(again.session()->cycles() == rig.right.cycles());
  CHECK_FALSE(rig.lock.isLocked());
}

TEST_CASE("RoomSnapshots refuses a snapshot with an Alto that halted, by its label, and takes one with an Alto that is off") {
  RunningRoomRig        rig(AltoIIPROMImagesFake::refusing());
  RefusingFunctionsFake unknown;
  rig.right.runSession()->session()->machine()->connect(Task::EMULATOR, &unknown);
  rig.room.powerOff(0);
  CHECK_NOTHROW(rig.snapshots.take());
  rig.runAFrame();
  CHECK_THROWS_WITH_AS(rig.snapshots.take(), "Right has halted", std::runtime_error);
  CHECK_FALSE(rig.lock.isLocked());
}
