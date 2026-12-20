#include "doctest.h"

#include "session/RealTimePacer.hpp"


static const double SIXTY_HERTZ_FRAME_MILLIS      = 1000.0 / 60;
static const double ONE_TWENTY_HERTZ_FRAME_MILLIS = 1000.0 / 120;

static bool isWholeCyclesOf(long long cycles, long long exact) {
  return cycles == exact || cycles == exact - 1;
}

TEST_CASE("RealTimePacer starts the clock on the first frame and runs no cycles in it") {
  RealTimePacer pacer;

  CHECK(pacer.cyclesFor(5000) == 0);
}

TEST_CASE("RealTimePacer runs the cycles a real Alto runs in the time since the previous frame, 5880000 a second, one every 170.068 ns (216339G sheet 14), where ContrAlto 2 runs one every 170 ns, 98039 a 60 Hz frame") {
  RealTimePacer pacer;
  pacer.cyclesFor(5000);

  CHECK(isWholeCyclesOf(pacer.cyclesFor(5000 + SIXTY_HERTZ_FRAME_MILLIS), 98000));
  CHECK(isWholeCyclesOf(pacer.cyclesFor(5000 + SIXTY_HERTZ_FRAME_MILLIS + ONE_TWENTY_HERTZ_FRAME_MILLIS), 49000));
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
  return cycles == 5879999 || cycles == 5880000;
}

TEST_CASE("RealTimePacer carries the fraction of a cycle to the next frame, so a second of frames at any rate runs a second of cycles, 5880000") {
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
  CHECK(pacer.cyclesFor(10000) == 294000);
  CHECK(isWholeCyclesOf(pacer.cyclesFor(10000 + SIXTY_HERTZ_FRAME_MILLIS), 98000));
}

TEST_CASE("RealTimePacer runs no cycles when no time has passed or the clock went back, and paces the next frame from then") {
  RealTimePacer pacer;
  pacer.cyclesFor(5000);

  CHECK(pacer.cyclesFor(5000) == 0);
  CHECK(pacer.cyclesFor(4000) == 0);
  CHECK(isWholeCyclesOf(pacer.cyclesFor(4000 + SIXTY_HERTZ_FRAME_MILLIS), 98000));
}
