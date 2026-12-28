#include "doctest.h"

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/RunningRoomRig.hpp"
#include "input/AltoKey.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/StartFromSnapshot.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const double MILLIS_OF_A_CALL = 600000;

TEST_CASE("RunningRoom steps every Alto of the room at each frame of its host") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  CHECK(rig.left.cycles() > 0);
  CHECK(rig.right.cycles() == rig.left.cycles());
}

TEST_CASE("RunningRoom paused runs no Alto, and once it resumes they go on from where they were, with no cycle for the time that went by") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  RunningRoomRig neverPaused(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  neverPaused.runAFrame();
  const long long cycles = rig.left.cycles();
  rig.room.pause();
  CHECK(rig.room.isPaused());
  rig.stepAfter(MILLIS_OF_A_CALL);
  CHECK(rig.left.cycles() == cycles);
  rig.room.resume();
  CHECK_FALSE(rig.room.isPaused());
  rig.stepAfter(RunningRoomRig::FRAME_MILLIS);
  neverPaused.stepAfter(RunningRoomRig::FRAME_MILLIS);
  CHECK(rig.left.cycles()  > cycles);
  CHECK(rig.left.cycles()  == neverPaused.left.cycles());
  CHECK(rig.right.cycles() == neverPaused.right.cycles());
}

TEST_CASE("RunningRoom turns one Alto off and on while the other goes on, and has its host show its power while the room is still locked") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  const long long cycles = rig.right.cycles();
  rig.room.powerOff(0);
  rig.stepAfter(RunningRoomRig::FRAME_MILLIS);
  CHECK(rig.left.cycles() == 0);
  CHECK(rig.right.cycles() > cycles);
  rig.room.powerOn(0);
  rig.stepAfter(RunningRoomRig::FRAME_MILLIS);
  CHECK(rig.left.cycles() > 0);
  CHECK(rig.left.powersShown() == std::vector<std::string>{ "off with the room locked", "on with the room locked" });
  CHECK(rig.right.powersShown().empty());
}

TEST_CASE("RunningRoom takes a snapshot from which every Alto goes on where it was") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  const RoomSnapshot taken = rig.room.snapshot();
  REQUIRE(taken.refusalFor(rig.plan) == "");
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  ConsoleSessionHost   host(&rig.host, out);
  RunSession           again = StartFromSnapshot(taken).sessionOf(rig.plan, 1, &proms, &host);
  CHECK(again.session()->cycles() == rig.right.cycles());
  CHECK_FALSE(rig.lock.isLocked());
}

TEST_CASE("RunningRoom refuses a snapshot with an Alto that halted, by its label, and takes one with an Alto that is off") {
  RunningRoomRig        rig(AltoIIPROMImagesFake::refusing());
  RefusingFunctionsFake unknown;
  rig.right.runSession()->session()->machine()->connect(Task::EMULATOR, &unknown);
  rig.room.powerOff(0);
  CHECK_NOTHROW(rig.room.snapshot());
  rig.runAFrame();
  CHECK_THROWS_WITH_AS(rig.room.snapshot(), "Right has halted", std::runtime_error);
  CHECK_FALSE(rig.lock.isLocked());
}

TEST_CASE("RunningRoom shows the Alto its stage focuses, the first in the overview, and offers the commands of the focused one only") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  CHECK_FALSE(rig.room.stage()->focused().has_value());
  CHECK(rig.room.shownMachine() == 0);
  CHECK(rig.room.offeredCommands().empty());
  rig.room.stage()->focus(1);
  CHECK(rig.room.shownMachine() == 1);
  REQUIRE(rig.room.offeredCommands().size() == 1);
  CHECK(rig.room.offeredCommands().at(0).typed() == rig.plan.machine(1).run().commands().at(0).typed());
}

TEST_CASE("RunningRoom of one Alto starts focused on it, so a run plays as it does alone: the Alto takes the keys of its host") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Room           plan  = RoomJSON::read("one.json", R"json({"name": "One", "machines": [{"label": "Only", "hostAddress": "101", "drive0": null}]})json");
  MillisClockFake      host;
  RoomClock            clock(&host);
  RoomLockSpy          lock;
  HostTurns            turns(plan.lanes());
  AudioSinkSpy         speaker;
  RunningMachineFake   only(plan.machine(0).run(), &proms, &clock, &lock);
  RunningRoom          room(plan, { &only }, &speaker, &clock, &lock, &turns);
  room.input()->altoKeyDown(AltoKey::A);
  CHECK(only.runSession()->session()->input()->pacer()->isAnyKeyDown());
}

TEST_CASE("RunningRoom gives the keys of its host to the Alto its stage focuses") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.room.stage()->focus(1);
  rig.room.input()->altoKeyDown(AltoKey::A);
  CHECK(rig.right.runSession()->session()->input()->pacer()->isAnyKeyDown());
  CHECK_FALSE(rig.left.runSession()->session()->input()->pacer()->isAnyKeyDown());
}
