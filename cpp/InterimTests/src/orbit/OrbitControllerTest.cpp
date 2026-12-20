#include "doctest.h"

#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"


static const unsigned short RESET = 1;

TEST_CASE("OrbitController after a RESET reports OrbitStatus 40B: stableROS on, and badROS, INCON, BEHIND and the ROS status nibble off, the values OrbitTest test 0 checks (Orbit guide 1.5 RESET and OrbitStatus; OrbitTest doc, test 0)") {
  const unsigned short stableROS = 0000040;
  NoROSAdapter         ros;
  OrbitController      orbit(&ros);
  orbit.control(RESET);
  CHECK(orbit.status() == stableROS);
  CHECK_FALSE(orbit.iacs());
}
