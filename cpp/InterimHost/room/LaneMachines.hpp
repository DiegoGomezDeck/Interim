#ifndef LaneMachines_hpp
#define LaneMachines_hpp

#include "RoomLane.hpp"
#include "SharedConversions.hpp"

#include <vector>


class LaneMachines {
public:
  template <typename Machine>
  static std::vector<Machine*> of(const RoomLane& lane, const std::vector<Machine*>& roomMachines) {
    std::vector<Machine*> machines;
    for (int index = 0; index < lane.size(); index++) {
      machines.push_back(roomMachines.at(SharedConversions::toIndex(lane.machine(index))));
    }
    return machines;
  }

};


#endif
