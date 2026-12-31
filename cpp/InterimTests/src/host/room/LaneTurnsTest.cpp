#include "doctest.h"

#include "RoomLane.hpp"
#include "fakes/CycledMachineSpy.hpp"
#include "fakes/EthernetTurnsCounter.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/SteppedMachineSpy.hpp"
#include "room/LaneTurns.hpp"
#include "room/RoomClock.hpp"

#include <string>
#include <vector>


static const int    NEVER_HALTS   = 1000000;
static const double ONE_MILLI     = 1;
static const int    TURN_CYCLES   = 1000;
static const bool   ON_THE_CABLE  = true;
static const bool   OFF_THE_CABLE = false;

static RoomLane laneOfTwo(bool onTheRoomCable) {
  return RoomLane(0, onTheRoomCable).with(1);
}

TEST_CASE("LaneTurns steps each machine of a lane off the room's cable once a turn, in the lane's order, each with its own pacer, as MachineTurns does") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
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

TEST_CASE("LaneTurns runs the machines of the lane of the room's cable as one CableLane: plugged into its hub, in turns of the 1000 cycles its cable takes to carry a signal, none stepped a frame on its own") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  LaneTurns                turns(laneOfTwo(ON_THE_CABLE), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  turns.step();
  host.setNowMillis(ONE_MILLI);
  turns.step();
  CHECK(steps.empty());
  CHECK(firstCycled.isPlugged());
  CHECK(secondCycled.isPlugged());
  REQUIRE(events.size() > 6 + TURN_CYCLES);
  CHECK(events[4] == "first starts at " + std::to_string(ONE_MILLI));
  CHECK(events[6] == "first cycles");
  CHECK(events[5 + TURN_CYCLES] == "first cycles");
  CHECK(events[6 + TURN_CYCLES] == "second cycles");
}

static int turnsGivenIn(bool onTheRoomCable) {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  EthernetTurnsCounter     counter;
  LaneTurns                turns(laneOfTwo(onTheRoomCable), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  turns.giveTurnsWith(&counter);
  turns.step();
  host.setNowMillis(ONE_MILLI);
  turns.step();
  return counter.turns();
}

TEST_CASE("LaneTurns gives the turns of the room's cable with the EthernetTurns of the host, and has none to give off the cable") {
  CHECK(turnsGivenIn(ON_THE_CABLE) > 0);
  CHECK(turnsGivenIn(OFF_THE_CABLE) == 0);
}

TEST_CASE("LaneTurns awaits the silence of its lane's cable for a snapshot, and runs no cycle of a lane off the cable, which has none to wait for") {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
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
  host.setNowMillis(ONE_MILLI);
  onTheCable.step();
  firstCycled.transceiver()->endTransmission();
  REQUIRE(secondCycled.transceiver()->carrier());
  onTheCable.awaitSilence();
  CHECK_FALSE(secondCycled.transceiver()->carrier());
  CHECK(steps.empty());
}

static void checkThatAPauseStops(bool onTheRoomCable) {
  std::vector<std::string> steps;
  std::vector<std::string> events;
  MillisClockFake          host;
  RoomClock                clock(&host);
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  CycledMachineSpy         firstCycled("first", &events, NEVER_HALTS);
  CycledMachineSpy         secondCycled("second", &events, NEVER_HALTS);
  LaneTurns                turns(laneOfTwo(onTheRoomCable), { &first, &second }, { &firstCycled, &secondCycled }, &clock);
  turns.step();
  const std::vector<std::string> stepsBefore  = steps;
  const std::vector<std::string> eventsBefore = events;
  clock.pause();
  host.setNowMillis(ONE_MILLI);
  turns.step();
  CHECK(steps == stepsBefore);
  CHECK(events == eventsBefore);
  clock.resume();
  turns.step();
  CHECK(steps.size() + events.size() > stepsBefore.size() + eventsBefore.size());
}

TEST_CASE("LaneTurns gives no turn while the room is paused, neither to machines off the room's cable nor to those on it, and gives them again once it resumes") {
  checkThatAPauseStops(OFF_THE_CABLE);
  checkThatAPauseStops(ON_THE_CABLE);
}
