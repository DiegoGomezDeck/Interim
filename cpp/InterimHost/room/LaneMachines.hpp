#ifndef LaneMachines_hpp
#define LaneMachines_hpp

#include "RoomLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/SteppedMachine.hpp"

#include <vector>


class LaneMachines {
public:
  static std::vector<SteppedMachine*> stepped(const RoomLane& lane, const std::vector<SteppedMachine*>& roomMachines);

  static std::vector<CycledMachine*> cycled(const RoomLane& lane, const std::vector<CycledMachine*>& roomMachines);

};


#endif
