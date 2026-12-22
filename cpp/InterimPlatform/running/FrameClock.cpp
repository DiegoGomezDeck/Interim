#include "FrameClock.hpp"


FrameClock::FrameClock() :
  _nowMillis(0)
{
}

double FrameClock::nowMillis() {
  return _nowMillis;
}

void FrameClock::nextFrame() {
  _nowMillis += FRAME_MILLIS;
}
