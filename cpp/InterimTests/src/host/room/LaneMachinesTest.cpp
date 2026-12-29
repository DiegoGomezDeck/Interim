#include "doctest.h"

#include "RoomLane.hpp"
#include "fakes/CycledMachineSpy.hpp"
#include "fakes/SteppedMachineSpy.hpp"
#include "room/LaneMachines.hpp"

#include <string>
#include <vector>


static const int NEVER_HALTS = 1000000;

static RoomLane laneOfTheFirstAndTheThird() {
  RoomLane lane(0, true);
  lane.add(2);
  return lane;
}

TEST_CASE("LaneMachines picks the stepped machines of a lane out of the room's, in the lane's order") {
  std::vector<std::string> steps;
  SteppedMachineSpy        first("first", &steps, NEVER_HALTS);
  SteppedMachineSpy        second("second", &steps, NEVER_HALTS);
  SteppedMachineSpy        third("third", &steps, NEVER_HALTS);
  CHECK(LaneMachines::stepped(laneOfTheFirstAndTheThird(), { &first, &second, &third }) == std::vector<SteppedMachine*>{ &first, &third });
}

TEST_CASE("LaneMachines picks the cycled machines of a lane out of the room's, in the lane's order") {
  std::vector<std::string> events;
  CycledMachineSpy         first("first", &events, NEVER_HALTS);
  CycledMachineSpy         second("second", &events, NEVER_HALTS);
  CycledMachineSpy         third("third", &events, NEVER_HALTS);
  CHECK(LaneMachines::cycled(laneOfTheFirstAndTheThird(), { &first, &second, &third }) == std::vector<CycledMachine*>{ &first, &third });
}
