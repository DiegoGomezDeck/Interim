#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "orbit/JumperedROSCable.hpp"
#include "orbit/OrbitController.hpp"
#include "timing/Scheduler.hpp"


TEST_CASE("JumperedROSCable answers status word 0 with the last ROS command and word 1 with its complement, every other word 0, as OrbitTest test 3 expects with the cable jumpered (OrbitTest doc tests 2 and 3; Orbit guide 1.5 WHICH)") {
  const int            addresses = 12;
  const int            auxShift  = 8;
  const unsigned short nibble    = 017;
  const int            expected[addresses] = {1, 4, 016, 5, 016, 013, 1, 012, 0, 0, 0, 0};
  Scheduler            scheduler;
  PriorityEncoder      wakeups;
  JumperedROSCable     ros;
  OrbitController      orbit(&scheduler, &wakeups, &ros);
  orbit.rosCommand(012345);
  for (int address = 0; address < addresses; address++) {
    orbit.control((unsigned short) (address << auxShift));
    CHECK((orbit.status() & nibble) == expected[address]);
  }
}
