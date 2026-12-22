#include "HeadlessRoom.hpp"

#include <filesystem>


HeadlessRoom::HeadlessRoom(const Room& room, const std::string& restricted, std::ostream& out) :
  _restricted(restricted),
  _stations(stationsOf(room, restricted, out)),
  _clock(),
  _lane(machinesOf(_stations), &_clock)
{
}

HeadlessRoom::HeadlessRoom(const Room& room, const RoomSnapshot& snapshot, const std::string& restricted, std::ostream& out) :
  _restricted(restricted),
  _stations(stationsOf(room, snapshot, restricted, out)),
  _clock(),
  _lane(machinesOf(_stations), &_clock)
{
}

std::vector<std::unique_ptr<HeadlessStation>> HeadlessRoom::stationsOf(const Room& room, const std::string& restricted, std::ostream& out) {
  std::vector<std::unique_ptr<HeadlessStation>> stations;
  for (int index = 0; index < room.size(); index++) {
    stations.push_back(std::make_unique<HeadlessStation>(room.machine(index).run(), restricted, out));
  }
  return stations;
}

std::vector<std::unique_ptr<HeadlessStation>> HeadlessRoom::stationsOf(const Room& room, const RoomSnapshot& snapshot, const std::string& restricted, std::ostream& out) {
  const std::vector<MachineSnapshot>&           machines = snapshot.machinesFor(room);
  std::vector<std::unique_ptr<HeadlessStation>> stations;
  for (int index = 0; index < room.size(); index++) {
    stations.push_back(std::make_unique<HeadlessStation>(room.machine(index).run(), machines[(size_t) index], restricted, out));
  }
  return stations;
}

std::vector<CycledMachine*> HeadlessRoom::machinesOf(const std::vector<std::unique_ptr<HeadlessStation>>& stations) {
  std::vector<CycledMachine*> machines;
  for (const std::unique_ptr<HeadlessStation>& station : stations) {
    machines.push_back(station->session());
  }
  return machines;
}

HeadlessStation& HeadlessRoom::station(int index) const {
  return *_stations.at((size_t) index);
}

void HeadlessRoom::runFor(long long cycles) {
  const long long end = _lane.cycles() + cycles;
  while (_lane.cycles() < end && !_lane.isHalted()) {
    _clock.nextFrame();
    _lane.step();
  }
}

void HeadlessRoom::type(int station, const std::string& text) {
  this->station(station).type(text);
}

void HeadlessRoom::saveTridentPack(int station, const std::string& path) {
  this->station(station).saveTridentPack(path);
}

void HeadlessRoom::saveSnapshot(const std::string& path) {
  snapshot().writeTo((std::filesystem::path(_restricted) / path).string());
}

RoomSnapshot HeadlessRoom::snapshot() {
  std::vector<MachineSnapshot> machines;
  _lane.awaitSilence();
  for (const std::unique_ptr<HeadlessStation>& station : _stations) {
    machines.push_back(station->snapshot());
  }
  return RoomSnapshot(machines);
}
