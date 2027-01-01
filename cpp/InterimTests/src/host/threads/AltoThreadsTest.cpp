#include "doctest.h"

#include "ethernet/EthernetStations.hpp"
#include "fakes/EthernetStationFake.hpp"
#include "fakes/EthernetStationSpy.hpp"
#include "fakes/MeetingStation.hpp"
#include "room/AltoThreads.hpp"

#include <algorithm>
#include <atomic>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>


static const int NEVER      = 1000000;
static const int ONE_TURN   = 1000;
static const int MANY_TURNS = 200 * ONE_TURN;

static void nothing() {
}

class BrokenStation : public EthernetStationFake {
public:
  void cycle() override {
    throw std::logic_error("broken");
  }

};

TEST_CASE("AltoThreads has a thread for each Alto on the cable, the one that gives the turns among them, but no more than the computer has processors") {
  const int processors = std::max(1, (int) std::thread::hardware_concurrency());
  CHECK(AltoThreads::countFor(1) == 1);
  CHECK(AltoThreads::countFor(2) == std::min(2, processors));
  CHECK(AltoThreads::countFor(1000) == processors);
}

TEST_CASE("AltoThreads runs the turns of the Altos of a cable at the same time, each on a thread: three that wait for one another meet") {
  std::atomic<int> present(0);
  MeetingStation   first(&present, 3);
  MeetingStation   second(&present, 3);
  MeetingStation   third(&present, 3);
  AltoThreads      threads(3, nothing);
  EthernetStations stations;
  stations.giveTurnsWith(&threads);
  stations.add(&first);
  stations.add(&second);
  stations.add(&third);
  REQUIRE(threads.size() == 3);
  stations.run(ONE_TURN);
  CHECK(present == 3);
  CHECK(first.cycles() == ONE_TURN);
  CHECK(second.cycles() == ONE_TURN);
  CHECK(third.cycles() == ONE_TURN);
}

static std::vector<long long> cyclesOfSevenAltosOn(int threadCount) {
  static const int                                 ALTOS = 7;
  std::vector<std::string>                         turns[ALTOS];
  std::vector<std::unique_ptr<EthernetStationSpy>> altos;
  std::vector<long long>                           cycles;
  AltoThreads                                      threads(threadCount, nothing);
  EthernetStations                                 stations;
  stations.giveTurnsWith(&threads);
  for (std::vector<std::string>& of : turns) {
    altos.push_back(std::make_unique<EthernetStationSpy>("alto", &of, NEVER));
    stations.add(altos.back().get());
  }
  stations.run(MANY_TURNS);
  CHECK(stations.cycles() == MANY_TURNS);
  for (const std::unique_ptr<EthernetStationSpy>& alto : altos) {
    cycles.push_back(alto->cycles());
  }
  return cycles;
}

TEST_CASE("AltoThreads gives each Alto all its turns when there are more Altos than threads, each at the pace of its crystal as on one thread") {
  CHECK(cyclesOfSevenAltosOn(3)    == cyclesOfSevenAltosOn(1));
  CHECK(cyclesOfSevenAltosOn(3)[0] == MANY_TURNS);
}

TEST_CASE("AltoThreads with one thread gives the turns in order on the thread that asks for them, with no helper") {
  std::vector<std::string> turns;
  std::vector<std::string> expected(ONE_TURN, "first");
  EthernetStationSpy       first("first", &turns, NEVER);
  EthernetStationSpy       second("second", &turns, NEVER);
  AltoThreads              threads(1, nothing);
  EthernetStations         stations;
  expected.insert(expected.end(), ONE_TURN, "second");
  stations.giveTurnsWith(&threads);
  stations.add(&first);
  stations.add(&second);
  stations.run(ONE_TURN);
  CHECK(threads.size() == 1);
  CHECK(turns == expected);
}

static std::vector<std::vector<unsigned short>> heardFromThree(EthernetTurns* turns) {
  EthernetStationFake first;
  EthernetStationFake second;
  EthernetStationFake third;
  EthernetStations    stations;
  stations.giveTurnsWith(turns);
  stations.add(&first);
  stations.add(&second);
  stations.add(&third);
  for (unsigned short packet = 0; packet < 20; packet++) {
    first.send({ packet, 1, 2, 3 });
    stations.run(5 * ONE_TURN);
    second.send({ packet, 4, 5 });
    stations.run(5 * ONE_TURN);
  }
  return third.received();
}

TEST_CASE("AltoThreads leaves on the cable what the turns in order do: a third Alto hears the same packets of two that send") {
  OrderedEthernetTurns                           ordered;
  AltoThreads                                    threads(3, nothing);
  const std::vector<std::vector<unsigned short>> heard = heardFromThree(&ordered);
  REQUIRE(heard.size() == 40);
  CHECK(heardFromThree(&threads) == heard);
}

TEST_CASE("AltoThreads has each helper prepare its thread once before it takes a turn, for the host to give it its priority") {
  std::atomic<int> prepared(0);
  std::atomic<int> present(0);
  MeetingStation   first(&present, 3);
  MeetingStation   second(&present, 3);
  MeetingStation   third(&present, 3);
  AltoThreads      threads(3, [&prepared]() { prepared++; });
  EthernetStations stations;
  stations.giveTurnsWith(&threads);
  stations.add(&first);
  stations.add(&second);
  stations.add(&third);
  stations.run(2 * ONE_TURN);
  CHECK(prepared == 2);
}

TEST_CASE("AltoThreads throws on the thread that asks for the turns what the turn of an Alto threw on another") {
  BrokenStation    first;
  BrokenStation    second;
  AltoThreads      threads(2, nothing);
  EthernetStations stations;
  stations.giveTurnsWith(&threads);
  stations.add(&first);
  stations.add(&second);
  CHECK_THROWS_WITH_AS(stations.run(ONE_TURN), "broken", std::logic_error);
}
