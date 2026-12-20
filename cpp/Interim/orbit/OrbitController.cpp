#include "OrbitController.hpp"

#include "words/Word16.hpp"


OrbitController::OrbitController(ROSInterface* ros) :
  _ros(ros),
  _iacs(false)
{
}

void OrbitController::control(unsigned short word) {
}

unsigned short OrbitController::status() const {
  return Word16::fromInt(STABLE_ROS | _ros->statusNibble(STATUS_ADDRESS));
}

bool OrbitController::iacs() const {
  return _iacs;
}
