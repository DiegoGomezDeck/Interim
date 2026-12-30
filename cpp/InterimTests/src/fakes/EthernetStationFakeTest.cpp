#include "doctest.h"

#include "ethernet/EthernetStations.hpp"
#include "fakes/EthernetStationFake.hpp"

#include <vector>


static const int WORD_CYCLES     = 32;
static const int CROSSED_CYCLES  = 1000 + WORD_CYCLES;
static const int MAX_WAIT_CYCLES = 3000;

static int cyclesToReceive(const std::vector<unsigned short>& words) {
  EthernetStationFake sender;
  EthernetStationFake receiver;
  EthernetStations    stations;
  int                 cycles = 0;
  stations.add(&sender);
  stations.add(&receiver);
  sender.send(words);
  while (receiver.received().empty() && cycles < MAX_WAIT_CYCLES) {
    stations.run(1);
    cycles++;
  }
  REQUIRE(receiver.received() == std::vector<std::vector<unsigned short>>({words}));
  return cycles;
}

TEST_CASE("EthernetStationFake sends a word every 32 cycles, the time of its 16 bits, and a checksum after the last, which the receiving station keeps to itself") {
  CHECK(cyclesToReceive({0001042, 0000602, 0123456}) - cyclesToReceive({0001042}) == 2 * WORD_CYCLES);
}

TEST_CASE("EthernetStationFake defers to a station whose carrier is on the cable, and sends once it has gone") {
  const std::vector<unsigned short> firstWords  = {0001042, 0000602};
  const std::vector<unsigned short> secondWords = {0001043, 0000603};
  EthernetStationFake               first;
  EthernetStationFake               second;
  EthernetStations                  stations;
  stations.add(&first);
  stations.add(&second);
  first.send(firstWords);
  stations.run(CROSSED_CYCLES);
  second.send(secondWords);
  stations.run(MAX_WAIT_CYCLES);
  CHECK(second.received() == std::vector<std::vector<unsigned short>>({firstWords}));
  CHECK(first.received()  == std::vector<std::vector<unsigned short>>({secondWords}));
}
