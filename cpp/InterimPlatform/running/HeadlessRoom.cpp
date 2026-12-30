#include "HeadlessRoom.hpp"

#include "room/LaneMachines.hpp"
#include "snapshots/OriginalPacks.hpp"

#include <filesystem>


HeadlessRoom::HeadlessRoom(const RoomFile& file, const std::string& resources, const std::string& restricted, std::ostream& out) :
  _file(file),
  _restricted(restricted),
  _stations(stationsOf(file.room(), resources, restricted, out)),
  _runSessions(runSessionsOf(_stations)),
  _sessions(_runSessions.sessions()),
  _lanes(lanesOf(file.room(), _sessions.cycled()))
{
}

HeadlessRoom::HeadlessRoom(const RoomFile& today, const RoomSnapshot& snapshot, const std::string& resources, const std::string& restricted, std::ostream& out) :
  _file(snapshot.roomFileOr(today)),
  _restricted(restricted),
  _stations(stationsOf(snapshot.roomOr(today.room()), snapshot, resources, restricted, out)),
  _runSessions(runSessionsOf(_stations)),
  _sessions(_runSessions.sessions()),
  _lanes(lanesOf(_file.room(), _sessions.cycled()))
{
}

std::vector<std::unique_ptr<HeadlessStation>> HeadlessRoom::stationsOf(const Room& room, const std::string& resources, const std::string& restricted, std::ostream& out) {
  std::vector<std::unique_ptr<HeadlessStation>> stations;
  for (int index = 0; index < room.size(); index++) {
    stations.push_back(std::make_unique<HeadlessStation>(room.machine(index).run(), resources, restricted, out));
  }
  return stations;
}

std::vector<std::unique_ptr<HeadlessStation>> HeadlessRoom::stationsOf(const Room& room, const RoomSnapshot& snapshot, const std::string& resources, const std::string& restricted, std::ostream& out) {
  const RoomSnapshot                            whole    = OriginalPacks(restricted).putBackIn(snapshot, room);
  const std::vector<MachineSnapshot>&           machines = whole.machinesFor(room);
  std::vector<std::unique_ptr<HeadlessStation>> stations;
  for (int index = 0; index < room.size(); index++) {
    stations.push_back(std::make_unique<HeadlessStation>(room.machine(index).run(), machines[(size_t) index], resources, restricted, out));
  }
  return stations;
}

RunSessions HeadlessRoom::runSessionsOf(const std::vector<std::unique_ptr<HeadlessStation>>& stations) {
  std::vector<RunSession*> sessions;
  for (const std::unique_ptr<HeadlessStation>& station : stations) {
    sessions.push_back(station->runSession());
  }
  return RunSessions(sessions);
}

std::vector<std::unique_ptr<HeadlessLane>> HeadlessRoom::lanesOf(const Room& room, const std::vector<CycledMachine*>& machines) {
  std::vector<std::unique_ptr<HeadlessLane>> lanes;
  for (const RoomLane& lane : room.lanes()) {
    lanes.push_back(std::make_unique<HeadlessLane>(LaneMachines::cycled(lane, machines)));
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
  _sessions.requireNoneHalted(_file.room());
  for (const std::unique_ptr<HeadlessLane>& lane : _lanes) {
    lane->awaitSilence();
  }
  return _runSessions.snapshot().withRoomFile(_file);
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
