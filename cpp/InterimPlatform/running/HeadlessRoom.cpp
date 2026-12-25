#include "HeadlessRoom.hpp"

#include "room/LaneMachines.hpp"
#include "snapshots/OriginalPacks.hpp"

#include <filesystem>


HeadlessRoom::HeadlessRoom(const RoomFile& file, const std::string& restricted, std::ostream& out) :
  _file(file),
  _restricted(restricted),
  _stations(stationsOf(file.room(), restricted, out)),
  _lanes(lanesOf(file.room(), machinesOf(_stations)))
{
}

HeadlessRoom::HeadlessRoom(const RoomFile& today, const RoomSnapshot& snapshot, const std::string& restricted, std::ostream& out) :
  _file(snapshot.roomFileOr(today)),
  _restricted(restricted),
  _stations(stationsOf(snapshot.roomOr(today.room()), snapshot, restricted, out)),
  _lanes(lanesOf(_file.room(), machinesOf(_stations)))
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
  const RoomSnapshot                            whole    = OriginalPacks(restricted).putBackIn(snapshot, room);
  const std::vector<MachineSnapshot>&           machines = whole.machinesFor(room);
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

std::vector<std::unique_ptr<HeadlessLane>> HeadlessRoom::lanesOf(const Room& room, const std::vector<CycledMachine*>& machines) {
  std::vector<std::unique_ptr<HeadlessLane>> lanes;
  for (const RoomLane& lane : room.lanes()) {
    lanes.push_back(std::make_unique<HeadlessLane>(LaneMachines::of(lane, machines)));
  }
  return lanes;
}

HeadlessStation& HeadlessRoom::station(int index) const {
  return *_stations.at((size_t) index);
}

void HeadlessRoom::runFor(long long cycles) {
  for (const std::unique_ptr<HeadlessLane>& lane : _lanes) {
    lane->runFor(cycles);
  }
}

void HeadlessRoom::type(int station, const std::string& text) {
  this->station(station).type(text);
}

void HeadlessRoom::savePack(int station, const std::string& path) {
  this->station(station).savePack(path);
}

void HeadlessRoom::saveSnapshot(const std::string& path) {
  snapshot().writeTo((std::filesystem::path(_restricted) / path).string());
}

RoomSnapshot HeadlessRoom::snapshot() {
  std::vector<MachineSnapshot> machines;
  for (const std::unique_ptr<HeadlessLane>& lane : _lanes) {
    lane->awaitSilence();
  }
  for (const std::unique_ptr<HeadlessStation>& station : _stations) {
    machines.push_back(station->snapshot());
  }
  return RoomSnapshot(machines).withRoomFile(_file);
}

void HeadlessRoom::savePicture(int station, const std::string& path) {
  this->station(station).savePicture(path);
}

bool HeadlessRoom::shows(int station, const std::string& text) {
  return this->station(station).shows(text);
}

bool HeadlessRoom::isInSwat(int station) {
  return this->station(station).isInSwat();
}
