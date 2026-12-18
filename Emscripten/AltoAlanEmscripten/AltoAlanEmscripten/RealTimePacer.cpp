#include "RealTimePacer.hpp"

#include "timing/Scheduler.hpp"


static const double NANOSECONDS_PER_MILLI = 1000000;
static const double CYCLES_PER_MILLI      = NANOSECONDS_PER_MILLI / Scheduler::CYCLE_NANOSECONDS;

RealTimePacer::RealTimePacer() :
  _started(false),
  _previousMillis(0)
{
}

int RealTimePacer::cyclesFor(double nowMillis) {
  const double elapsedMillis = _started ? nowMillis - _previousMillis : 0;
  _started        = true;
  _previousMillis = nowMillis;
  return (int) (elapsedMillis * CYCLES_PER_MILLI);
}
