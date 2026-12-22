#include "WheelPinch.hpp"

#include <cmath>


WheelPinch::WheelPinch() :
  _gesture(),
  _delta(0),
  _lastMillis(0)
{
}

PinchTurn WheelPinch::turned(double delta, double millis) {
  if (millis - _lastMillis > REST_MILLIS) {
    _gesture.began();
    _delta = 0;
  }
  _lastMillis = millis;
  _delta     += delta;
  return _gesture.changed(std::exp(-_delta / DELTA_OF_A_NATURAL_SCALE));
}
