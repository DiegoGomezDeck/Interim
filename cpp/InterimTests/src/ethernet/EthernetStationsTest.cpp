#include "doctest.h"

#include "ethernet/EthernetStations.hpp"
#include "fakes/AltoRig.hpp"
#include "fakes/EthernetStationSpy.hpp"
#include "system/Alto.hpp"

#include <string>
#include <vector>


static const int NEVER = 1000000;

TEST_CASE("EthernetStations plugs each station into a port of its own on one EthernetHub: what one transmits is carrier at the others once the hub has cycled, and none at itself") {
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  EthernetStationSpy       third("third", &turns, NEVER);
  EthernetStations         stations;
  stations.add(&first);
  stations.add(&second);
  stations.add(&third);
  first.transceiver()->transmit(0123);
  stations.run(2);
  CHECK(second.transceiver()->carrier());
  CHECK(third.transceiver()->carrier());
  CHECK_FALSE(first.transceiver()->carrier());
}

TEST_CASE("EthernetStations runs in turns of one cycle, station by station in the order they were added") {
  std::vector<std::string> turns;
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  EthernetStations         stations;
  stations.add(&first);
  stations.add(&second);
  stations.run(2);
  CHECK(turns == std::vector<std::string>{ "first", "second", "first", "second" });
  CHECK(stations.cycles() == 2);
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

TEST_CASE("EthernetStations has a silent cable but while a packet is on it: from the packet's first word until its last bit has left, with the end of the signal the others hear") {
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
  while (second.transceiver()->carrier()) {
    CHECK_FALSE(stations.isCableSilent());
    stations.run(1);
  }
  CHECK(stations.isCableSilent());
}
