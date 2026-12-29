#include "RoomLane.hpp"

#include "SharedConversions.hpp"


RoomLane::RoomLane(int machine, bool onTheRoomCable) :
  RoomLane(std::vector<int>{ machine }, onTheRoomCable)
{
}

RoomLane::RoomLane(const std::vector<int>& machines, bool onTheRoomCable) :
  _machines(machines),
  _onTheRoomCable(onTheRoomCable)
{
}

RoomLane RoomLane::with(int machine) const {
  std::vector<int> machines = _machines;
  machines.push_back(machine);
  return RoomLane(machines, _onTheRoomCable);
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
