#include "doctest.h"

#include "ethernet/EthernetStations.hpp"
#include "fakes/AltoRig.hpp"
#include "fakes/EthernetStationFake.hpp"
#include "fakes/EthernetStationSpy.hpp"
#include "system/Alto.hpp"

#include <string>
#include <vector>


static const int NEVER              = 1000000;
static const int LONGEST_TURN       = 1000;
static const int PROPAGATION_CYCLES = 1000;

TEST_CASE("EthernetStations plugs each station into a port of its own on one EthernetHub: what one transmits is carrier at the others once it has crossed the cable, and none at itself") {
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  EthernetStationSpy       third("third", &turns, NEVER);
  EthernetStations         stations;
  stations.add(&first);
  stations.add(&second);
  stations.add(&third);
  first.transceiver()->transmit(0123);
  stations.run(PROPAGATION_CYCLES);
  CHECK(second.transceiver()->carrier());
  CHECK(third.transceiver()->carrier());
  CHECK_FALSE(first.transceiver()->carrier());
}

class EthernetTurnsSpy : public EthernetTurns {
public:
  std::vector<int> cycles;

  void take(EthernetStations* stations, int turnCycles) override {
    cycles.push_back(turnCycles);
    for (int station = stations->size() - 1; station >= 0; station--) {
      stations->takeTurn(station, turnCycles);
    }
  }

};

TEST_CASE("EthernetStations leaves each turn to the EthernetTurns it is given, which may run the stations in any order or at once") {
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  EthernetTurnsSpy         lastFirst;
  EthernetStations         stations;
  stations.add(&first);
  stations.add(&second);
  stations.giveTurnsWith(&lastFirst);
  stations.run(LONGEST_TURN + 1);
  CHECK(lastFirst.cycles == std::vector<int>({ LONGEST_TURN, 1 }));
  REQUIRE(turns.size() == 2 * (LONGEST_TURN + 1));
  CHECK(turns[0] == "second");
  CHECK(turns[LONGEST_TURN] == "first");
  CHECK(stations.cycles() == LONGEST_TURN + 1);
}

TEST_CASE("EthernetStations gives each station, in the order they were added, a turn of the cycles a signal takes to cross the cable, so that nothing sent in a turn is due in it, and a last turn of the cycles left") {
  const int                cyclesLeft = 2;
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  EthernetStations         stations;
  std::vector<std::string> expected;
  stations.add(&first);
  stations.add(&second);
  expected.insert(expected.end(), LONGEST_TURN, "first");
  expected.insert(expected.end(), LONGEST_TURN, "second");
  expected.insert(expected.end(), cyclesLeft, "first");
  expected.insert(expected.end(), cyclesLeft, "second");
  stations.run(LONGEST_TURN + cyclesLeft);
  CHECK(turns == expected);
  CHECK(stations.cycles() == LONGEST_TURN + cyclesLeft);
}

static std::vector<std::vector<unsigned short>> receivedInRunsOf(int cycles) {
  const int           totalCycles = 12000;
  EthernetStationFake first;
  EthernetStationFake second;
  EthernetStationFake listener;
  EthernetStations    stations;
  stations.add(&first);
  stations.add(&second);
  stations.add(&listener);
  first.send(std::vector<unsigned short>(100, 0000042));
  stations.run(1200);
  second.send(std::vector<unsigned short>(50, 0000043));
  for (int ran = 0; ran < totalCycles; ran += cycles) {
    stations.run(cycles);
  }
  return listener.received();
}

TEST_CASE("EthernetStations carries the same packets whatever the length of its turns, for a signal is heard at the cycle it arrives") {
  const std::vector<std::vector<unsigned short>> inTurnsOfOneCycle = receivedInRunsOf(1);
  CHECK(inTurnsOfOneCycle == std::vector<std::vector<unsigned short>>{ std::vector<unsigned short>(100, 0000042), std::vector<unsigned short>(50, 0000043) });
  CHECK(receivedInRunsOf(40) == inTurnsOfOneCycle);
  CHECK(receivedInRunsOf(1000) == inTurnsOfOneCycle);
  CHECK(receivedInRunsOf(12000) == inTurnsOfOneCycle);
}

TEST_CASE("EthernetStations gives no turn to a station halted when a run starts, and is halted once every station is") {
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, 1);
  EthernetStationSpy       second("second", &turns, 2);
  EthernetStations         stations;
  stations.add(&first);
  stations.add(&second);
  stations.run(1);
  CHECK_FALSE(stations.isHalted());
  turns.clear();
  stations.run(1);
  CHECK(turns == std::vector<std::string>{ "second" });
  CHECK(stations.isHalted());
}

TEST_CASE("EthernetStations runs two Altos and their cable to the same cycle") {
  const int        cycles = 1000;
  const AltoRig    rig;
  Alto             first  = rig.altoOnHostAddress(1);
  Alto             second = rig.altoOnHostAddress(2);
  EthernetStations stations;
  stations.add(&first);
  stations.add(&second);
  stations.run(cycles);
  CHECK(first.cycles() == cycles);
  CHECK(second.cycles() == cycles);
  CHECK(stations.cycles() == cycles);
}

static std::vector<long long> cyclesRunInTurnsOf(int cycles) {
  const int           aSecond = 5882000;
  EthernetStationFake first;
  EthernetStationFake second;
  EthernetStationFake third;
  EthernetStations    stations;
  stations.add(&first);
  stations.add(&second);
  stations.add(&third);
  for (int ran = 0; ran < aSecond; ran += cycles) {
    stations.run(cycles);
  }
  return { first.cycles() - aSecond, second.cycles() - aSecond, third.cycles() - aSecond };
}

TEST_CASE("EthernetStations runs each station at the pace of its own crystal, so that two never stay in step: in a second of the first, the nominal one, the second runs 358 cycles more, 61 in a million, and the third 717, whatever the length of the turns") {
  CHECK(cyclesRunInTurnsOf(1000) == std::vector<long long>({ 0, 358, 717 }));
  CHECK(cyclesRunInTurnsOf(40)   == std::vector<long long>({ 0, 358, 717 }));
}

TEST_CASE("EthernetStations carries whole every packet of a station that runs faster than the cable's clock") {
  const int           packets      = 200;
  const int           packetCycles = 5000;
  EthernetStationFake first;
  EthernetStationFake second;
  EthernetStations    stations;
  stations.add(&first);
  stations.add(&second);
  for (int packet = 0; packet < packets; packet++) {
    second.send(std::vector<unsigned short>(100, 0000042));
    stations.run(packetCycles);
  }
  CHECK(first.received() == std::vector<std::vector<unsigned short>>(packets, std::vector<unsigned short>(100, 0000042)));
}

TEST_CASE("EthernetStations has a silent cable but while a packet is on it: from the packet's first word until its last bit has reached the others") {
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  EthernetStations         stations;
  stations.add(&first);
  stations.add(&second);
  CHECK(stations.isCableSilent());
  first.transceiver()->transmit(0123);
  CHECK_FALSE(stations.isCableSilent());
  stations.run(1);
  CHECK_FALSE(stations.isCableSilent());
  first.transceiver()->endTransmission();
  stations.run(PROPAGATION_CYCLES);
  while (second.transceiver()->carrier()) {
    CHECK_FALSE(stations.isCableSilent());
    stations.run(1);
  }
  CHECK(stations.isCableSilent());
}
