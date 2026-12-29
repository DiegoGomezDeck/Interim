#include "RealTimePacer.hpp"

#include "SharedConversions.hpp"
#include "timing/AltoTiming.hpp"

#include <algorithm>


static const double CYCLES_PER_SECOND = AltoTiming::CYCLES_PER_SECOND;
static const double MILLIS_PER_SECOND = AltoTiming::NANOSECONDS_PER_SECOND / AltoTiming::NANOSECONDS_PER_MILLI;
static const double NO_MILLIS         = 0;

RealTimePacer::RealTimePacer() :
  _started(false),
  _previousMillis(0),
  _owedCycles(0)
{
}

int RealTimePacer::cyclesFor(double nowMillis) {
  _owedCycles += std::clamp(millisSincePreviousFrame(nowMillis), NO_MILLIS, MAX_FRAME_MILLIS) * CYCLES_PER_SECOND / MILLIS_PER_SECOND;
  return takeWholeOwedCycles();
}

double RealTimePacer::millisSincePreviousFrame(double nowMillis) {
  const double elapsedMillis = _started ? nowMillis - _previousMillis : NO_MILLIS;
  _started        = true;
  _previousMillis = nowMillis;
  return elapsedMillis;
}

int RealTimePacer::takeWholeOwedCycles() {
  const int wholeCycles = SharedConversions::truncated(_owedCycles);
  _owedCycles          -= wholeCycles;
  return wholeCycles;
}
