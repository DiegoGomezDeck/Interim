#include "CabledRoomRun.hpp"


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
