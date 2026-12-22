#ifndef FrameClock_hpp
#define FrameClock_hpp

#include "session/MillisClock.hpp"


class FrameClock : public MillisClock {
private:
  static const int FRAME_MILLIS = 20;

  double _nowMillis;

public:
  FrameClock();

  double nowMillis() override;

  void nextFrame();

};


#endif
