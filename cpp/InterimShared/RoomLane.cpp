#include "RoomLane.hpp"

#include "SharedConversions.hpp"


RoomLane::RoomLane(int machine, bool onTheRoomCable) :
  _machines(),
  _onTheRoomCable(onTheRoomCable)
{
  add(machine);
}

void RoomLane::add(int machine) {
  _machines.push_back(machine);
}

int RoomLane::size() const {
  return SharedConversions::toInt(_machines.size());
}

int RoomLane::machine(int index) const {
  return _machines.at(SharedConversions::toIndex(index));
}

bool RoomLane::isOnTheRoomCable() const {
  return _onTheRoomCable;
}
