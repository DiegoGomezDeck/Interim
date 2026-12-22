#ifndef WheelPinch_hpp
#define WheelPinch_hpp

#include "room/PinchGesture.hpp"
#include "room/PinchTurn.hpp"


class WheelPinch {
private:
  static constexpr double DELTA_OF_A_NATURAL_SCALE = 100;
  static constexpr double REST_MILLIS              = 300;

  PinchGesture _gesture;
  double       _delta;
  double       _lastMillis;

public:
  WheelPinch();

  PinchTurn turned(double delta, double millis);

};


#endif
