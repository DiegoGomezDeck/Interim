#include "RoomWiring.hpp"

#include "room/AltoDevices.hpp"

#include <algorithm>


RoomWiring::RoomWiring() :
  _onTheCable(),
  _devices()
{
}

RoomWiring RoomWiring::none() {
  return RoomWiring();
}

RoomWiring RoomWiring::of(const Room& room) {
  RoomWiring wiring;
  for (int machine = 0; machine < room.size(); machine++) {
    wiring._onTheCable.push_back(room.machine(machine).isOnTheRoomCable());
    wiring._devices.push_back(AltoDevices::of(room.machine(machine).run()));
  }
  return wiring;
}

int RoomWiring::machines() const {
  return (int) _devices.size();
}

bool RoomWiring::isEmpty() const {
  return !hasCable() && !hasDevices();
}

bool RoomWiring::hasCable() const {
  return std::count(_onTheCable.begin(), _onTheCable.end(), true) > 0;
}

bool RoomWiring::hasDevices() const {
  return std::any_of(_devices.begin(), _devices.end(), [](const std::vector<AltoDevice>& devices) { return !devices.empty(); });
}

bool RoomWiring::isOnTheCable(int machine) const {
  return _onTheCable[(size_t) machine];
}

const std::vector<AltoDevice>& RoomWiring::devicesOf(int machine) const {
  return _devices[(size_t) machine];
}

RowLanes RoomWiring::lanes() const {
  return RowLanes(hasCable() ? CABLE_LANE : 0, hasDevices() ? DEVICES_LANE : 0);
}
