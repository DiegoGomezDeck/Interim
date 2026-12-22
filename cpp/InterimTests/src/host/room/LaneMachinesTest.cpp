#include "doctest.h"

#include "RoomLane.hpp"
#include "room/LaneMachines.hpp"

#include <vector>


TEST_CASE("LaneMachines picks the machines of a lane out of the room's, in the lane's order") {
  int              first  = 1;
  int              second = 2;
  int              third  = 3;
  RoomLane         lane(0, true);
  lane.add(2);
  CHECK(LaneMachines::of(lane, std::vector<int*>{ &first, &second, &third }) == std::vector<int*>{ &first, &third });
}
