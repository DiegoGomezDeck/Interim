#include "doctest.h"

#include "audio/Loudspeaker.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RunningRoomRig.hpp"
#include "fakes/UTILOUTMicrocodeFake.hpp"
#include "input/AltoKey.hpp"
#include "panels/PageRect.hpp"

#include <string>
#include <vector>


static const double         MILLIS_OF_A_CALL = 600000;
static const unsigned short UTILOUT_9        = 0000100;
static const PageRect       PAGE(0, 0, 1400, 1000);

TEST_CASE("RunningRoom steps every Alto of the room at each frame of its host") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  CHECK(rig.left.cycles() > 0);
  CHECK(rig.right.cycles() >= rig.left.cycles());
  CHECK(rig.right.cycles() <= (double) rig.left.cycles() * 1.0001);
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

TEST_CASE("RunningRoom starts one Alto again, off and on, while the other goes on, and only turns on one that is off") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.runAFrame();
  const long long left  = rig.left.cycles();
  const long long right = rig.right.cycles();
  rig.room.startAgain(0);
  CHECK(rig.left.cycles() < left);
  CHECK(rig.right.cycles() == right);
  rig.room.powerOff(0);
  rig.room.startAgain(0);
  CHECK(rig.left.powersShown() == std::vector<std::string>{ "off with the room locked", "on with the room locked", "off with the room locked", "on with the room locked" });
  CHECK(rig.right.powersShown().empty());
}

TEST_CASE("RunningRoom draws the drive of an Alto once it holds a pack") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.room.stage()->resize(PAGE, PAGE, 1);
  CHECK(rig.room.stage()->schematic().devices().empty());
  rig.room.showPack(1, DiskUnit::DP1, "blank.dsk");
  CHECK(rig.room.stage()->schematic().devices().size() == 1);
}

TEST_CASE("RunningRoom shows the Alto its stage focuses, the first from the start, and offers the commands of the focused one only") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  CHECK(rig.room.stage()->focused() == 0);
  CHECK(rig.room.shownMachine() == 0);
  CHECK(rig.room.offeredCommands().size() == rig.plan.machine(0).run().commands().size());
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

TEST_CASE("RunningRoom with no speaker of its own leaves each Alto the one it has, so the Alto that loses the focus is still heard") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const Room           plan  = RoomJSON::read("two.json", R"json({"name": "Two", "machines": [
    {"label": "Left", "hostAddress": "101", "drive0": null}, {"label": "Right", "hostAddress": "102", "drive0": null}]})json");
  MillisClockFake      host;
  RoomClock            clock(&host);
  RoomLockSpy          lock;
  HostTurns            turns(plan.lanes());
  AudioSinkSpy         leftSpeaker;
  RunningMachineFake   left(plan.machine(0).run(), &proms, &clock, &lock);
  RunningMachineFake   right(plan.machine(1).run(), &proms, &clock, &lock);
  left.session()->connectAudioSink(&leftSpeaker);
  left.session()->plugLoudspeaker();
  RunningRoom          room(plan, { &left, &right }, &clock, &lock, &turns);
  room.stage()->focus(1);
  UTILOUTMicrocodeFake::storeAtUTILOUT(left.session()->machine(), UTILOUT_9);
  CHECK(leftSpeaker.samples() == std::vector<unsigned short>({ Loudspeaker::PUSHED }));
}

TEST_CASE("RunningRoom gives the keys of its host to the Alto its stage focuses") {
  RunningRoomRig rig(AltoIIPROMImagesFake::running());
  rig.room.stage()->focus(1);
  rig.room.input()->altoKeyDown(AltoKey::A);
  CHECK(rig.right.runSession()->session()->input()->pacer()->isAnyKeyDown());
  CHECK_FALSE(rig.left.runSession()->session()->input()->pacer()->isAnyKeyDown());
}

TEST_CASE("RunningRoom tells whoever follows its focus the Alto its stage focuses, from the one with the focus when it starts to follow") {
  RunningRoomRig  rig(AltoIIPROMImagesFake::running());
  MachineFocusSpy follower;
  rig.room.followFocus(&follower);
  rig.room.stage()->focus(1);
  CHECK(follower.focuses() == std::vector<int>{ 0, 1 });
}
