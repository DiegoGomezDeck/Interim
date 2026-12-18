#include "doctest.h"

#include "RealTimePacer.hpp"


static const double SIXTY_HERTZ_FRAME_MILLIS      = 1000.0 / 60;
static const double ONE_TWENTY_HERTZ_FRAME_MILLIS = 1000.0 / 120;

TEST_CASE("RealTimePacer starts the clock on the first frame and runs no cycles in it") {
  RealTimePacer pacer;

  CHECK(pacer.cyclesFor(5000) == 0);
}

TEST_CASE("RealTimePacer runs the cycles a real Alto runs in the time since the previous frame, one every 170 ns") {
  RealTimePacer pacer;
  pacer.cyclesFor(5000);

  CHECK(pacer.cyclesFor(5000 + SIXTY_HERTZ_FRAME_MILLIS) == 98039);
  CHECK(pacer.cyclesFor(5000 + SIXTY_HERTZ_FRAME_MILLIS + ONE_TWENTY_HERTZ_FRAME_MILLIS) == 49019);
}
