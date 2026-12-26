#include "CabledRoomRun.hpp"

#include "doctest.h"

#include "screen/ScreenText.hpp"


CabledRoomRun::CabledRoomRun(const Room& room) :
  _stations(stationsOf(room)),
  _clock(),
  _lane(machinesOf(_stations), &_clock)
{
}

std::vector<std::unique_ptr<CabledStation>> CabledRoomRun::stationsOf(const Room& room) {
  std::vector<std::unique_ptr<CabledStation>> stations;
  for (int index = 0; index < room.size(); index++) {
    stations.push_back(std::make_unique<CabledStation>(room.machine(index).run()));
  }
  return stations;
}

CabledRoomRun::CabledRoomRun(const Room& room, const RoomSnapshot& snapshot) :
  _stations(stationsOf(room, snapshot)),
  _clock(),
  _lane(machinesOf(_stations), &_clock)
{
}

std::vector<std::unique_ptr<CabledStation>> CabledRoomRun::stationsOf(const Room& room, const RoomSnapshot& snapshot) {
  std::vector<std::unique_ptr<CabledStation>> stations;
  for (const MachineSnapshot& machine : snapshot.machinesFor(room)) {
    stations.push_back(std::make_unique<CabledStation>(room.machine((int) stations.size()).run(), machine));
  }
  return stations;
}

std::vector<CycledMachine*> CabledRoomRun::machinesOf(const std::vector<std::unique_ptr<CabledStation>>& stations) {
  std::vector<CycledMachine*> machines;
  for (const std::unique_ptr<CabledStation>& station : stations) {
    machines.push_back(station->session());
  }
  return machines;
}

CabledStation& CabledRoomRun::station(int index) {
  return *_stations[(size_t) index];
}

void CabledRoomRun::runUntil(long long cycle) {
  while (_lane.cycles() < cycle) {
    _clock.setNowMillis(_clock.nowMillis() + FRAME_MILLIS);
    _lane.step();
  }
}

void CabledRoomRun::runFor(long long cycles) {
  runUntil(_lane.cycles() + cycles);
}

void CabledRoomRun::runUntilTyped(int station) {
  while (!_stations[(size_t) station]->session()->input()->isAtRest()) {
    _clock.setNowMillis(_clock.nowMillis() + FRAME_MILLIS);
    _lane.step();
  }
}

void CabledRoomRun::runUntilShown(CabledStation* station, const ALFont& font, const std::string& text, long long maxCycles) {
  const ScreenText screen(station->frameBuffer(), font);
  const long long  lastCycle = _lane.cycles() + maxCycles;
  while (!screen.shows(text) && _lane.cycles() < lastCycle) {
    runFor(POLL_CYCLES);
  }
  INFO("no \"" << text << "\" on the screen after " << maxCycles << " microcycles");
  REQUIRE(screen.shows(text));
}

RoomSnapshot CabledRoomRun::snapshot() {
  std::vector<MachineSnapshot> machines;
  _lane.awaitSilence();
  for (const std::unique_ptr<CabledStation>& station : _stations) {
    machines.push_back(station->snapshot());
  }
  return RoomSnapshot(machines);
}
