#include "doctest.h"

#include "session/RealTimePacer.hpp"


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

static long long cyclesInOneSecondOfFrames(int framesPerSecond) {
  const double startMillis = 5000;
  RealTimePacer pacer;
  long long     cycles = pacer.cyclesFor(startMillis);
  for (int frame = 1; frame <= framesPerSecond; frame++) {
    cycles += pacer.cyclesFor(startMillis + 1000.0 * frame / framesPerSecond);
  }
  return cycles;
}

static bool isOneSecondOfCycles(long long cycles) {
  return cycles == 5882352 || cycles == 5882353;
}

TEST_CASE("RealTimePacer carries the fraction of a cycle to the next frame, so a second of frames at any rate runs a second of cycles, 5882352.9") {
  CHECK(isOneSecondOfCycles(cyclesInOneSecondOfFrames(60)));
  CHECK(isOneSecondOfCycles(cyclesInOneSecondOfFrames(120)));
  CHECK(isOneSecondOfCycles(cyclesInOneSecondOfFrames(144)));
  CHECK(isOneSecondOfCycles(cyclesInOneSecondOfFrames(75)));
  CHECK(isOneSecondOfCycles(cyclesInOneSecondOfFrames(33)));
  CHECK(isOneSecondOfCycles(cyclesInOneSecondOfFrames(241)));
}

TEST_CASE("RealTimePacer runs at most MAX_FRAME_MILLIS, 50 ms, three 60 Hz frames, after a slow frame or a hidden tab, and owes nothing for the rest") {
  RealTimePacer pacer;
  pacer.cyclesFor(5000);

  CHECK(RealTimePacer::MAX_FRAME_MILLIS == 50);
  CHECK(pacer.cyclesFor(10000) == 294117);
  CHECK(pacer.cyclesFor(10000 + SIXTY_HERTZ_FRAME_MILLIS) == 98039);
}

TEST_CASE("RealTimePacer runs no cycles when no time has passed or the clock went back, and paces the next frame from then") {
  RealTimePacer pacer;
  pacer.cyclesFor(5000);

  CHECK(pacer.cyclesFor(5000) == 0);
  CHECK(pacer.cyclesFor(4000) == 0);
  CHECK(pacer.cyclesFor(4000 + SIXTY_HERTZ_FRAME_MILLIS) == 98039);
}
