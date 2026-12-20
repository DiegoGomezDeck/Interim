#include "OrbitController.hpp"

#include "microcode/Task.hpp"
#include "words/Word16.hpp"


OrbitController::OrbitController(Scheduler* scheduler, PriorityEncoder* wakeups, ROSInterface* ros) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _ros(ros),
  _refreshTimer(),
  _run(false),
  _refresh(false),
  _iacs(false),
  _goAway(false),
  _slotTake(false),
  _statusAddress(0)
{
}

void OrbitController::reset() {
  _refreshTimer.connect(this);
  _scheduler->schedule(&_refreshTimer, REFRESH_NANOSECONDS);
}

void OrbitController::refreshTimer(long long skew) {
  _refresh = true;
  _scheduler->schedule(&_refreshTimer, REFRESH_NANOSECONDS - skew);
  updateWakeup();
}

bool OrbitController::refresh() const {
  return _refresh;
}

void OrbitController::startf(unsigned short bus) {
  if ((bus & PRINTERS) != 0) {
    _run    = true;
    _iacs   = false;
    _goAway = false;
    updateWakeup();
  }
}

void OrbitController::block() {
  _run = false;
  updateWakeup();
}

void OrbitController::boot() {
  block();
}

void OrbitController::updateWakeup() {
  if (_run && (_refresh || !_goAway)) {
    _wakeups->assertWakeup(Task::ORBIT);
  } else {
    _wakeups->removeWakeup(Task::ORBIT);
  }
}

void OrbitController::control(unsigned short word) {
  if ((word & RESET) != 0) {
    resetOrbit();
  }
  if ((word & CLRFRESH) != 0) {
    _refresh = false;
  }
  if ((word & WHICH) == 0) {
    _statusAddress = (word >> AUX_SHIFT) & STATUS_ADDRESSES;
  }
  if ((word & SET_GOAWAY) != 0) {
    _goAway = true;
  }
  if ((word & ESS) != 0) {
    _slotTake = (word & SLOTTAKE) != 0;
  }
  updateWakeup();
}

void OrbitController::resetOrbit() {
  _iacs     = false;
  _goAway   = false;
  _slotTake = false;
}

unsigned short OrbitController::status() const {
  return Word16::fromInt(STABLE_ROS | _ros->statusNibble(_statusAddress));
}

void OrbitController::dbcWidthSet(unsigned short word) {
  _iacs = true;
}

bool OrbitController::iacs() const {
  return _iacs;
}

bool OrbitController::slotTake() const {
  return _slotTake;
}
