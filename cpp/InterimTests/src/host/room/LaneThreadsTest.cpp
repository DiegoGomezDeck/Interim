#include "doctest.h"

#include "RoomLane.hpp"
#include "fakes/CycledMachineSpy.hpp"
#include "fakes/FrameTimersFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/SteppedMachineSpy.hpp"
#include "room/LaneThreads.hpp"
#include "room/RoomClock.hpp"

#include <string>
#include <vector>


static const int    NEVER_HALTS   = 1000000;
static const double ONE_MILLI     = 1;
static const bool   ON_THE_CABLE  = true;
static const bool   OFF_THE_CABLE = false;

TEST_CASE("LaneThreads steps each lane at the frames of a timer of its own, and none at the host's") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  FrameTimersFake          timers;
  LaneThreads              threads({ RoomLane(0, OFF_THE_CABLE), RoomLane(1, OFF_THE_CABLE) }, &timers);
  threads.start({ &first, &second }, { &firstCycled, &secondCycled }, &clock);
  REQUIRE(timers.size() == 2);
  threads.frame();
  CHECK(steps.empty());
  timers.fire(1);
  CHECK(steps == std::vector<std::string>{ "second" });
  timers.fire(0);
  CHECK(steps == std::vector<std::string>{ "second", "first" });
}

TEST_CASE("LaneThreads stopped steps no lane again") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        only("only", &steps, NEVER_HALTS);
  CycledMachineSpy         onlyCycled("only", &events, NEVER_HALTS);
  FrameTimersFake          timers;
  LaneThreads              threads({ RoomLane(0, OFF_THE_CABLE) }, &timers);
  threads.start({ &only }, { &onlyCycled }, &clock);
  threads.stop();
  timers.fire(0);
  CHECK(steps.empty());
}

TEST_CASE("LaneThreads awaits the silence of the room's cable for a snapshot") {
  std::vector<std::string> steps;
  std::vector<std::string> firstEvents;
  std::vector<std::string> secondEvents;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &firstEvents, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &secondEvents, NEVER_HALTS);
  const RoomLane           cabled = RoomLane(0, ON_THE_CABLE).with(1);
  FrameTimersFake          timers;
  LaneThreads              threads({ cabled }, &timers);
  threads.start({ &first, &second }, { &firstCycled, &secondCycled }, &clock);
  timers.fire(0);
  firstCycled.transceiver()->transmit(0123);
  host.setNowMillis(ONE_MILLI);
  timers.fire(0);
  firstCycled.transceiver()->endTransmission();
  REQUIRE(secondCycled.transceiver()->carrier());
  threads.awaitSilence();
  CHECK_FALSE(secondCycled.transceiver()->carrier());
}
