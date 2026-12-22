#include "doctest.h"

#include "running/SteadyRunClock.hpp"


TEST_CASE("SteadyRunClock tells the time since it was made, and waits at least the milliseconds it is told to") {
  SteadyRunClock clock;
  const double   start = clock.nowMillis();
  CHECK(start >= 0);
  clock.waitMillis(2);
  CHECK(clock.nowMillis() >= start + 2);
}
