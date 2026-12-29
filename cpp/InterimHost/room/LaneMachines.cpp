#include "LaneMachines.hpp"

#include "SharedConversions.hpp"


std::vector<SteppedMachine*> LaneMachines::stepped(const RoomLane& lane, const std::vector<SteppedMachine*>& roomMachines) {
  std::vector<SteppedMachine*> machines;
  for (int index = 0; index < lane.size(); index++) {
    machines.push_back(roomMachines.at(SharedConversions::toIndex(lane.machine(index))));
  }
  return machines;
}

std::vector<CycledMachine*> LaneMachines::cycled(const RoomLane& lane, const std::vector<CycledMachine*>& roomMachines) {
  std::vector<CycledMachine*> machines;
  for (int index = 0; index < lane.size(); index++) {
    machines.push_back(roomMachines.at(SharedConversions::toIndex(lane.machine(index))));
  }
  return machines;
}
