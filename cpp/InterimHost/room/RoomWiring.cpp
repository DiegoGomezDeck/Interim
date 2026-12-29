#include "RoomWiring.hpp"

#include "SharedConversions.hpp"
#include "room/AltoDevices.hpp"


RoomWiring::RoomWiring(const std::vector<bool>& onTheCable, const std::vector<std::vector<AltoDevice>>& devices, bool isBeside) :
  _onTheCable(onTheCable),
  _devices(devices),
  _isBeside(isBeside)
{
}

RoomWiring RoomWiring::none() {
  return RoomWiring({}, {}, false);
}

RoomWiring RoomWiring::of(const Room& room) {
  std::vector<Run> runs;
  for (int machine = 0; machine < room.size(); machine++) {
    runs.push_back(room.machine(machine).run());
  }
  return of(room, runs);
}

RoomWiring RoomWiring::of(const Room& room, const std::vector<Run>& runs) {
  std::vector<bool>                    onTheCable;
  std::vector<std::vector<AltoDevice>> devices;
  for (int machine = 0; machine < room.size(); machine++) {
    onTheCable.push_back(room.machine(machine).isOnTheRoomCable());
    devices.push_back(AltoDevices::of(runs[SharedConversions::toIndex(machine)]));
  }
  return RoomWiring(onTheCable, devices, false);
}

RoomWiring RoomWiring::withDevicesBeside() const {
  return RoomWiring(_onTheCable, _devices, true);
}

RoomWiring RoomWiring::withoutDrawnDevices() const {
  std::vector<std::vector<AltoDevice>> kept;
  for (const std::vector<AltoDevice>& devices : _devices) {
    std::vector<AltoDevice> others;
    for (const AltoDevice& device : devices) {
      if (!device.isDrawnWithItsAlto()) {
        others.push_back(device);
      }
    }
    kept.push_back(others);
  }
  return RoomWiring(_onTheCable, kept, _isBeside);
}

bool RoomWiring::hasDevicesBeside() const {
  return _isBeside;
}

int RoomWiring::machines() const {
  return SharedConversions::toInt(_devices.size());
}

bool RoomWiring::isEmpty() const {
  return !hasCable() && !hasDevices();
}

bool RoomWiring::hasCable() const {
  for (int machine = 0; machine < machines(); machine++) {
    if (isOnTheCable(machine)) {
      return true;
    }
  }
  return false;
}

bool RoomWiring::hasDevices() const {
  for (const std::vector<AltoDevice>& devices : _devices) {
    if (!devices.empty()) {
      return true;
    }
  }
  return false;
}

bool RoomWiring::isOnTheCable(int machine) const {
  return _onTheCable[SharedConversions::toIndex(machine)];
}

const std::vector<AltoDevice>& RoomWiring::devicesOf(int machine) const {
  return _devices[SharedConversions::toIndex(machine)];
}

RowLanes RoomWiring::lanes() const {
  const double above = hasCable() ? CABLE_LANE : 0;
  if (!hasDevices()) {
    return RowLanes(above, 0, 0);
  }
  return _isBeside ? RowLanes(above, 0, DEVICES_BESIDE_LANE) : RowLanes(above, DEVICES_LANE, 0);
}
