#include "doctest.h"

#include "RoomLane.hpp"
#include "fakes/CycledMachineSpy.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/SteppedMachineSpy.hpp"
#include "room/LaneTurns.hpp"

#include <string>
#include <vector>


static const int    NEVER_HALTS   = 1000000;
static const double ONE_MILLI     = 1;
static const bool   ON_THE_CABLE  = true;
static const bool   OFF_THE_CABLE = false;

static RoomLane laneOfTwo(bool onTheRoomCable) {
  RoomLane lane(0, onTheRoomCable);
  lane.add(1);
  return lane;
}

TEST_CASE("LaneTurns steps each machine of a lane off the room's cable once a turn, in the lane's order, each with its own pacer, as MachineTurns does") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          clock;
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  LaneTurns                turns(laneOfTwo(OFF_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  turns.step();
  CHECK(steps == std::vector<std::string>{ "first", "second" });
  CHECK(events.empty());
  CHECK_FALSE(firstCycled.isPlugged());
}

TEST_CASE("LaneTurns runs the machines of the lane of the room's cable as one CableLane: plugged into its hub, in turns of one cycle, none stepped a frame on its own") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          clock;
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  LaneTurns                turns(laneOfTwo(ON_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  turns.step();
  clock.setNowMillis(ONE_MILLI);
  turns.step();
  CHECK(steps.empty());
  CHECK(firstCycled.isPlugged());
  CHECK(secondCycled.isPlugged());
  REQUIRE(events.size() > 6);
  CHECK(events[4] == "first starts at " + std::to_string(ONE_MILLI));
  CHECK(events[6] == "first cycles");
  CHECK(events[7] == "second cycles");
}

TEST_CASE("LaneTurns is over once every machine of the lane has halted, on the cable or off it") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          clock;
  SteppedMachineSpy        first("first", &steps, 1);
  SteppedMachineSpy        second("second", &steps, 1);
  CycledMachineSpy         firstCycled("first", &events, 1);
  CycledMachineSpy         secondCycled("second", &events, 1);
  LaneTurns                offTheCable(laneOfTwo(OFF_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  CHECK_FALSE(offTheCable.isOver());
  offTheCable.step();
  CHECK(offTheCable.isOver());
  LaneTurns                onTheCable(laneOfTwo(ON_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  CHECK_FALSE(onTheCable.isOver());
  onTheCable.step();
  clock.setNowMillis(ONE_MILLI);
  onTheCable.step();
  CHECK(onTheCable.isOver());
}

TEST_CASE("LaneTurns awaits the silence of its lane's cable for a snapshot, and runs no cycle of a lane off the cable, which has none to wait for") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          clock;
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  LaneTurns                offTheCable(laneOfTwo(OFF_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  offTheCable.awaitSilence();
  CHECK(events.empty());
  LaneTurns                onTheCable(laneOfTwo(ON_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  onTheCable.step();
  firstCycled.transceiver()->transmit(0123);
  clock.setNowMillis(ONE_MILLI);
  onTheCable.step();
  firstCycled.transceiver()->endTransmission();
  REQUIRE(secondCycled.transceiver()->carrier());
  onTheCable.awaitSilence();
  CHECK_FALSE(secondCycled.transceiver()->carrier());
  CHECK(steps.empty());
}
