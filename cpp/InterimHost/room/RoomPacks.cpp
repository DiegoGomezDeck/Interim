#include "RoomPacks.hpp"

#include "SharedConversions.hpp"


RoomPacks::RoomPacks(const Room& room) :
  _room(room),
  _drives0(),
  _drives1()
{
  for (int machine = 0; machine < room.size(); machine++) {
    _drives0.push_back(room.machine(machine).run().drive0());
    _drives1.push_back(room.machine(machine).run().drive1());
  }
}

void RoomPacks::change(int machine, DiskUnit unit, const std::string& pack) {
  if (unit == DiskUnit::DP0) {
    _drives0[SharedConversions::toIndex(machine)] = pack;
  }
  else {
    _drives1[SharedConversions::toIndex(machine)] = pack;
  }
}

RoomWiring RoomPacks::wiring() const {
  std::vector<Run> runs;
  for (int machine = 0; machine < _room.size(); machine++) {
    const size_t index = SharedConversions::toIndex(machine);
    runs.push_back(_room.machine(machine).run().withPacks(_drives0[index], _drives1[index]));
  }
  return RoomWiring::of(_room, runs);
}
