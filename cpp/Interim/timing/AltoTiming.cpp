#include "AltoTiming.hpp"


long long AltoTiming::cyclesIn(long long nanoseconds) {
  return nanoseconds / CYCLE_NANOSECONDS;
}
