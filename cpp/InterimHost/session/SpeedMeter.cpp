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
    startWindow(cycles, startMillis);
    return false;
  }
  countFrame(startMillis, endMillis);
  if (!windowIsOver(startMillis)) {
    return false;
  }
  _speed.measure(cycles - _startCycles, startMillis - _startMillis, _frames, _frameMillis);
  startWindow(cycles, startMillis);
  return true;
}

void SpeedMeter::startWindow(long long cycles, double startMillis) {
  _started     = true;
  _startCycles = cycles;
  _startMillis = startMillis;
  _frames      = 0;
  _frameMillis = 0;
}

void SpeedMeter::countFrame(double startMillis, double endMillis) {
  _frames++;
  _frameMillis += endMillis - startMillis;
}

bool SpeedMeter::windowIsOver(double startMillis) const {
  return startMillis - _startMillis >= _windowMillis;
}

const Speed& SpeedMeter::speed() const {
  return _speed;
}
