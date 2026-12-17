#include "SpeedMeter.hpp"


SpeedMeter::SpeedMeter(double windowMillis) :
  _windowMillis(windowMillis),
  _started(false),
  _startCycles(0),
  _startMillis(0),
  _frames(0),
  _frameMillis(0),
  _speed(0, windowMillis, 0, 0)
{
}

bool SpeedMeter::frameRan(long long cycles, double startMillis, double endMillis) {
  if (!_started) {
    startWindow(cycles, endMillis);
    return false;
  }
  countFrame(startMillis, endMillis);
  if (!windowIsOver(endMillis)) {
    return false;
  }
  _speed = Speed(cycles - _startCycles, endMillis - _startMillis, _frames, _frameMillis);
  startWindow(cycles, endMillis);
  return true;
}

void SpeedMeter::startWindow(long long cycles, double nowMillis) {
  _started     = true;
  _startCycles = cycles;
  _startMillis = nowMillis;
  _frames      = 0;
  _frameMillis = 0;
}

void SpeedMeter::countFrame(double startMillis, double endMillis) {
  _frames++;
  _frameMillis += endMillis - startMillis;
}

bool SpeedMeter::windowIsOver(double nowMillis) const {
  return nowMillis - _startMillis >= _windowMillis;
}

const Speed& SpeedMeter::speed() const {
  return _speed;
}
