#include "doctest.h"

#include "orbit/NoROSAdapter.hpp"
#include "orbit/OrbitController.hpp"


static const unsigned short RESET    = 1;
static const unsigned short SLOTTAKE = 0100;
static const unsigned short ESS      = 0200;

TEST_CASE("OrbitController after a RESET reports OrbitStatus 40B: stableROS on, and badROS, INCON, BEHIND and the ROS status nibble off, the values OrbitTest test 0 checks (Orbit guide 1.5 RESET and OrbitStatus; OrbitTest doc, test 0)") {
  const unsigned short stableROS = 0000040;
  NoROSAdapter         ros;
  OrbitController      orbit(&ros);
  orbit.control(RESET);
  CHECK(orbit.status() == stableROS);
  CHECK_FALSE(orbit.iacs());
}

TEST_CASE("OrbitController's OrbitControl with ESS and SLOTTAKE (300B) gives the output to the adapter, and with ESS alone (200B) takes it back, as ESS enables changing SLOTTAKE (Orbit guide 1.5; ContrAlto 2 clears it only on RESET)") {
  NoROSAdapter    ros;
  OrbitController orbit(&ros);
  orbit.control(ESS | SLOTTAKE);
  CHECK(orbit.slotTake());
  orbit.control(ESS);
  CHECK_FALSE(orbit.slotTake());
  orbit.control(SLOTTAKE);
  CHECK_FALSE(orbit.slotTake());
  orbit.control(ESS | SLOTTAKE);
  orbit.control(RESET);
  CHECK_FALSE(orbit.slotTake());
}
