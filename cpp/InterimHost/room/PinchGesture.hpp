#ifndef PinchGesture_hpp
#define PinchGesture_hpp

#include "room/PinchTurn.hpp"


class PinchGesture {
private:
  static constexpr double APART_SCALE    = 1.15;
  static constexpr double TOGETHER_SCALE = 1 / APART_SCALE;

  bool _turned;

public:
  PinchGesture();

  void began();

  PinchTurn changed(double scale);

};


#endif
