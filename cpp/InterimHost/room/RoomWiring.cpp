#include "RoomWiring.hpp"

#include "SharedConversions.hpp"
#include "room/AltoDevices.hpp"


RoomWiring::RoomWiring(const std::vector<bool>& onTheCable, const std::vector<std::vector<AltoDevice>>& devices, bool isBeside, bool isDrawn) :
  _onTheCable(onTheCable),
  _devices(devices),
  _isBeside(isBeside),
  _isDrawn(isDrawn)
{
}

RoomWiring RoomWiring::none() {
  return RoomWiring({}, {}, false, false);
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
  return RoomWiring(onTheCable, devices, false, false);
}

RoomWiring RoomWiring::withDevicesBeside() const {
  return RoomWiring(_onTheCable, _devices, true, false);
}

RoomWiring RoomWiring::withDrawnDevices() const {
  return RoomWiring(_onTheCable, _devices, false, true);
}

bool RoomWiring::hasDrawnDevices() const {
  return _isDrawn;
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

bool RoomWiring::hasFirstPack(int machine) const {
  if (machine >= machines()) {
    return false;
  }
  for (const AltoDevice& device : devicesOf(machine)) {
    if (device.isOfEveryAlto()) {
      return true;
    }
  }
  return false;
}

AltoDevice RoomWiring::firstDriveOf(int machine) const {
  if (machine < machines()) {
    for (const AltoDevice& device : devicesOf(machine)) {
      if (device.isOfEveryAlto()) {
        return device;
      }
    }
  }
  return AltoDevice(DeviceKind::FIRST_DIABLO, "Diablo");
}

bool RoomWiring::hasDover(int machine) const {
  for (const AltoDevice& device : devicesOf(machine)) {
    if (device.kind() == DeviceKind::DOVER) {
      return true;
    }
  }
  return false;
}

bool RoomWiring::countsSheetsOn(const AltoDevice& device, int machine) const {
  return device.kind() == DeviceKind::DOVER || (device.kind() == DeviceKind::HYTYPE && !hasDover(machine));
}

RowLanes RoomWiring::lanes() const {
  const double above = hasCable() ? CABLE_LANE : 0;
  if (_isDrawn || !hasDevices()) {
    return RowLanes(above, 0, 0);
  }
  return _isBeside ? RowLanes(above, 0, DEVICES_BESIDE_LANE) : RowLanes(above, DEVICES_LANE, 0);
}
