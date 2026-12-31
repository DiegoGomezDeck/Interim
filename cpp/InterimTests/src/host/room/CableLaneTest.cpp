#include "doctest.h"

#include "fakes/CycledMachineSpy.hpp"
#include "fakes/EthernetTurnsCounter.hpp"
#include "fakes/MillisClockFake.hpp"
#include "room/CableLane.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>


static const int    NEVER                = 1000000;
static const int    TURN_CYCLES          = 1000;
static const int    CYCLES_IN_ONE_MILLI  = 5880;
static const double ONE_MILLI            = 1;
static const double FIRST_FRAME_MILLIS   = 0;

TEST_CASE("CableLane plugs each of its machines into a port of its own on one EthernetHub: what one transmits is carrier at the others once it has crossed the cable, and none at itself") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         first("first", &events, NEVER);
  CycledMachineSpy         second("second", &events, NEVER);
  CycledMachineSpy         third("third", &events, NEVER);
  CableLane                lane({ &first, &second, &third }, &clock);
  REQUIRE(first.isPlugged());
  REQUIRE(second.isPlugged());
  REQUIRE(third.isPlugged());
  CHECK(first.transceiver() != second.transceiver());
  CHECK(second.transceiver() != third.transceiver());
  first.transceiver()->transmit(0123);
  lane.step();
  clock.setNowMillis(ONE_MILLI);
  lane.step();
  CHECK(second.transceiver()->carrier());
  CHECK(third.transceiver()->carrier());
  CHECK_FALSE(first.transceiver()->carrier());
}

TEST_CASE("CableLane starts the frame of each machine at its clock's time, runs the cycles real time owes the lane, one pacer for all, in turns of 1000, machine by machine in the lane's order, and a last turn of the cycles left, then ends each frame") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         first("first", &events, NEVER);
  CycledMachineSpy         second("second", &events, NEVER);
  CableLane                lane({ &first, &second }, &clock);
  lane.step();
  CHECK(events == std::vector<std::string>{ "first starts at " + std::to_string(FIRST_FRAME_MILLIS), "second starts at " + std::to_string(FIRST_FRAME_MILLIS), "first ends", "second ends" });
  events.clear();
  clock.setNowMillis(ONE_MILLI);
  lane.step();
  REQUIRE(events.size() == 2 + 2 * CYCLES_IN_ONE_MILLI + 2);
  CHECK(events[0] == "first starts at " + std::to_string(ONE_MILLI));
  CHECK(events[1] == "second starts at " + std::to_string(ONE_MILLI));
  std::vector<std::string> turns;
  for (int left = CYCLES_IN_ONE_MILLI; left > 0; left -= TURN_CYCLES) {
    turns.insert(turns.end(), (size_t) std::min(left, TURN_CYCLES), "first cycles");
    turns.insert(turns.end(), (size_t) std::min(left, TURN_CYCLES), "second cycles");
  }
  CHECK(std::vector<std::string>(events.begin() + 2, events.end() - 2) == turns);
  CHECK(events[events.size() - 2] == "first ends");
  CHECK(events[events.size() - 1] == "second ends");
  CHECK(lane.cycles() == CYCLES_IN_ONE_MILLI);
}

TEST_CASE("CableLane gives the turns of its machines with the EthernetTurns the host gives it, as one that runs each on a thread") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         only("only", &events, NEVER);
  EthernetTurnsCounter     counter;
  CableLane                lane({ &only }, &clock);
  lane.giveTurnsWith(&counter);
  lane.step();
  clock.setNowMillis(ONE_MILLI);
  lane.step();
  CHECK(counter.turns() == CYCLES_IN_ONE_MILLI / TURN_CYCLES + 1);
}

TEST_CASE("CableLane leaves out of a frame a machine halted at its start, and the others take their turns on; it is halted once every machine is") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         first("first", &events, 1);
  CycledMachineSpy         second("second", &events, NEVER);
  CableLane                lane({ &first, &second }, &clock);
  lane.step();
  clock.setNowMillis(ONE_MILLI);
  lane.step();
  CHECK(first.isHalted());
  CHECK_FALSE(lane.isHalted());
  events.clear();
  clock.setNowMillis(2 * ONE_MILLI);
  lane.step();
  REQUIRE(events.size() == 1 + CYCLES_IN_ONE_MILLI + 1);
  CHECK(events[0] == "second starts at " + std::to_string(2 * ONE_MILLI));
  CHECK(events[1] == "second cycles");
  CHECK(events[events.size() - 1] == "second ends");
}

TEST_CASE("CableLane is halted once every one of its machines has halted") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         first("first", &events, 1);
  CycledMachineSpy         second("second", &events, 1);
  CableLane                lane({ &first, &second }, &clock);
  CHECK_FALSE(lane.isHalted());
  lane.step();
  clock.setNowMillis(ONE_MILLI);
  lane.step();
  CHECK(lane.isHalted());
}

TEST_CASE("CableLane awaits the silence of its cable, as a snapshot of its machines needs: it cycles them in turns while a packet is on it, not a cycle more, and none when it is silent already") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         first("first", &events, NEVER);
  CycledMachineSpy         second("second", &events, NEVER);
  CableLane                lane({ &first, &second }, &clock);
  lane.step();
  first.transceiver()->transmit(0123);
  clock.setNowMillis(ONE_MILLI);
  lane.step();
  first.transceiver()->endTransmission();
  events.clear();
  lane.awaitSilence();
  const long long silentCycle = lane.cycles();
  const long long turns       = silentCycle - CYCLES_IN_ONE_MILLI;
  REQUIRE(turns > 0);
  CHECK((long long) events.size() == 2 * turns);
  CHECK(events[0] == "first cycles");
  CHECK(events[1] == "second cycles");
  CHECK_FALSE(second.transceiver()->carrier());
  lane.awaitSilence();
  CHECK(lane.cycles() == silentCycle);
}

TEST_CASE("CableLane gives up its wait for a silent cable after a second of Alto time, rather than run for ever behind a machine that halted as it transmitted, and says why") {
  std::vector<std::string> events;
  MillisClockFake          clock;
  CycledMachineSpy         halted("halted", &events, 0);
  CableLane                lane({ &halted }, &clock);
  halted.transceiver()->transmit(0123);
  CHECK_THROWS_WITH_AS(lane.awaitSilence(), "no snapshot: after one more second of Alto time there is still a packet on the Ethernet cable", std::runtime_error);
  CHECK(lane.cycles() == CableLane::LONGEST_WAIT_CYCLES);
}
