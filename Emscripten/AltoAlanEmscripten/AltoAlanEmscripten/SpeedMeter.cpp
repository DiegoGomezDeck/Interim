#include "SpeedMeter.hpp"


SpeedMeter::SpeedMeter(double windowMillis) :
  _windowMillis(windowMillis),
  _started(false),
  _startCycles(0),
  _startMillis(0),
  _speed(0, windowMillis)
{
}

bool SpeedMeter::frameRan(long long cycles, double nowMillis) {
  if (!_started) {
    startWindow(cycles, nowMillis);
    return false;
  }
  if (!windowIsOver(nowMillis)) {
    return false;
  }
  _speed = Speed(cycles - _startCycles, nowMillis - _startMillis);
  startWindow(cycles, nowMillis);
  return true;
}

void SpeedMeter::startWindow(long long cycles, double nowMillis) {
  _started     = true;
  _startCycles = cycles;
  _startMillis = nowMillis;
}

bool SpeedMeter::windowIsOver(double nowMillis) const {
  return nowMillis - _startMillis >= _windowMillis;
}

const Speed& SpeedMeter::speed() const {
  return _speed;
}
