#include "RealTimePacer.hpp"

#include "timing/AltoTiming.hpp"

#include <algorithm>


static const double CYCLES_PER_MILLI = static_cast<double>(AltoTiming::NANOSECONDS_PER_MILLI) / AltoTiming::CYCLE_NANOSECONDS;
static const double NO_MILLIS        = 0;

RealTimePacer::RealTimePacer() :
  _started(false),
  _previousMillis(0),
  _owedCycles(0)
{
}

int RealTimePacer::cyclesFor(double nowMillis) {
  _owedCycles += CYCLES_PER_MILLI * std::clamp(millisSincePreviousFrame(nowMillis), NO_MILLIS, MAX_FRAME_MILLIS);
  return takeWholeOwedCycles();
}

double RealTimePacer::millisSincePreviousFrame(double nowMillis) {
  const double elapsedMillis = _started ? nowMillis - _previousMillis : NO_MILLIS;
  _started        = true;
  _previousMillis = nowMillis;
  return elapsedMillis;
}

int RealTimePacer::takeWholeOwedCycles() {
  const int wholeCycles = (int) _owedCycles;
  _owedCycles          -= wholeCycles;
  return wholeCycles;
}
