#ifndef RunningRoomRig_hpp
#define RunningRoomRig_hpp

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RoomLockSpy.hpp"
#include "fakes/RunningMachineFake.hpp"
#include "room/HostTurns.hpp"
#include "room/RoomClock.hpp"
#include "room/RunningRoom.hpp"
#include "running/RunSessions.hpp"
#include "snapshots/RoomSnapshots.hpp"

#include <string>


class RunningRoomRig {
private:
  static constexpr const char* TWO = R"json({"name": "Two", "machines": [
    {"label": "Left", "hostAddress": "101", "drive0": null, "commands": [{"label": "Left", "text": "left"}]},
    {"label": "Right", "hostAddress": "102", "drive0": null, "commands": [{"label": "Right", "text": "right"}]}]})json";

  const PROMImagesFake _proms;
  double               _millis;

public:
  static constexpr double FRAME_MILLIS = 20;

  const Room         plan;
  MillisClockFake    host;
  RoomClock          clock;
  RoomLockSpy        lock;
  HostTurns          turns;
  AudioSinkSpy       speaker;
  RunningMachineFake left;
  RunningMachineFake right;
  RunningRoom        room;
  RoomSnapshots      snapshots;

  explicit RunningRoomRig(const PROMImagesFake& proms) :
    _proms(proms),
    _millis(0),
    plan(RoomJSON::read("two.json", TWO)),
    host(),
    clock(&host),
    lock(),
    turns(plan.lanes()),
    speaker(),
    left(plan.machine(0).run(), &_proms, &clock, &lock),
    right(plan.machine(1).run(), &_proms, &clock, &lock),
    room(plan, { &left, &right }, &speaker, &clock, &lock, &turns),
    snapshots(plan, &lock, &turns, RunSessions({ left.runSession(), right.runSession() }))
  {
  }

  void stepAfter(double millis) {
    _millis += millis;
    host.setNowMillis(_millis);
    room.step();
  }

  void runAFrame() {
    stepAfter(0);
    stepAfter(FRAME_MILLIS);
  }

};


#endif
