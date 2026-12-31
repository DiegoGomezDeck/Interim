#include "doctest.h"

#include "RoomLane.hpp"
#include "fakes/CycledMachineSpy.hpp"
#include "fakes/FrameTimersFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/SteppedMachineSpy.hpp"
#include "room/AltoThreads.hpp"
#include "room/LaneThreads.hpp"
#include "room/RoomClock.hpp"

#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <vector>


static const int  NEVER_HALTS   = 1000000;
static const bool OFF_THE_CABLE = false;
static const bool ON_THE_CABLE  = true;

TEST_CASE("LaneThreads steps no lane while the host has the room locked: the lane waits for its lock") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        only("only", &steps, NEVER_HALTS);
  CycledMachineSpy         onlyCycled("only", &events, NEVER_HALTS);
  FrameTimersFake          timers;
  LaneThreads              threads({ RoomLane(0, OFF_THE_CABLE) }, &timers);
  std::atomic<bool>        stepped(false);
  threads.start({ &only }, { &onlyCycled }, &clock);
  threads.lock()->lock();
  std::thread lane([&timers, &stepped]() {
    timers.fire(0);
    stepped = true;
  });
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  CHECK_FALSE(stepped);
  threads.lock()->unlock();
  lane.join();
  CHECK(steps == std::vector<std::string>{ "only" });
}

TEST_CASE("LaneThreads runs the Altos of the room's cable each on a thread, and has the host raise each one it starts to the priority of its timers' threads") {
  std::vector<std::string> steps;
  std::vector<std::string> firstEvents;
  std::vector<std::string> secondEvents;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &firstEvents, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &secondEvents, NEVER_HALTS);
  FrameTimersFake          timers;
  {
    LaneThreads threads({ RoomLane(0, ON_THE_CABLE).with(1) }, &timers);
    threads.start({ &first, &second }, { &firstCycled, &secondCycled }, &clock);
    timers.fire(0);
    host.setNowMillis(1);
    timers.fire(0);
  }
  CHECK(timers.raisedThreads() == AltoThreads::countFor(2) - 1);
  CHECK(firstEvents.size() == secondEvents.size());
  CHECK(firstEvents.size() > 1000);
}
