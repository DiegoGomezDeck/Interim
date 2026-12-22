#include "AltoTiming.hpp"


long long AltoTiming::cyclesIn(long long nanoseconds) {
  return nanoseconds / NOMINAL_CYCLE_NANOSECONDS;
}

long long AltoTiming::schedulerNanoseconds(long long nanoseconds) {
  return nanoseconds * NOMINAL_CYCLE_NANOSECONDS * CYCLES_PER_SECOND / NANOSECONDS_PER_SECOND;
}
