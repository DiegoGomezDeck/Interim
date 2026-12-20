#include "OrbitController.hpp"

#include "words/Word16.hpp"


OrbitController::OrbitController(ROSInterface* ros) :
  _ros(ros),
  _iacs(false),
  _slotTake(false)
{
}

void OrbitController::control(unsigned short word) {
  if ((word & RESET) != 0) {
    resetOrbit();
  }
  if ((word & ESS) != 0) {
    _slotTake = (word & SLOTTAKE) != 0;
  }
}

void OrbitController::resetOrbit() {
  _slotTake = false;
}

unsigned short OrbitController::status() const {
  return Word16::fromInt(STABLE_ROS | _ros->statusNibble(STATUS_ADDRESS));
}

bool OrbitController::iacs() const {
  return _iacs;
}

bool OrbitController::slotTake() const {
  return _slotTake;
}
