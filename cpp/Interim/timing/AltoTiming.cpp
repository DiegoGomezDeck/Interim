#include "AltoTiming.hpp"


long long AltoTiming::cyclesIn(long long nanoseconds) {
  return nanoseconds / CYCLE_NANOSECONDS;
}

long long AltoTiming::clockTime(long long nanoseconds) {
  return nanoseconds * CYCLE_NANOSECONDS * CYCLES_PER_SECOND / NANOSECONDS_PER_SECOND;
}
