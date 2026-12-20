#include "doctest.h"

#include "session/RealTimePacer.hpp"
#include "session/Speed.hpp"
#include "session/SpeedMeter.hpp"


static const double ONE_SECOND = 1000;

TEST_CASE("SpeedMeter has no Speed until a second has passed since the first frame") {
  SpeedMeter meter(ONE_SECOND);

  CHECK(!meter.frameRan(100000, 0, 10));
  CHECK(!meter.frameRan(200000, 500, 510));
  CHECK(!meter.frameRan(300000, 999, 1009));
}

TEST_CASE("SpeedMeter measures the cycles and time since the first frame") {
  SpeedMeter meter(ONE_SECOND);
  meter.frameRan(100000, 0, 10);

  CHECK(meter.frameRan(6100000, 1000, 1010));
  CHECK(meter.speed().cyclesPerSecond() == doctest::Approx(6000000));
}

TEST_CASE("SpeedMeter measures the time the frames since the first one took") {
  SpeedMeter meter(ONE_SECOND);
  meter.frameRan(100000, 0, 10);
  meter.frameRan(3100000, 500, 506);

  CHECK(meter.frameRan(6100000, 1000, 1010));
  CHECK(meter.speed().millisPerFrame() == doctest::Approx(8));
}

TEST_CASE("SpeedMeter starts a new second after each Speed") {
  SpeedMeter meter(ONE_SECOND);
  meter.frameRan(100000, 0, 10);
  meter.frameRan(6100000, 1000, 1010);

  CHECK(!meter.frameRan(9100000, 1500, 1510));
  CHECK(meter.frameRan(12100000, 2000, 2010));
  CHECK(meter.speed().cyclesPerSecond() == doctest::Approx(6000000));
  CHECK(meter.speed().millisPerFrame() == doctest::Approx(10));
}

TEST_CASE("SpeedMeter reads real time when each frame runs the cycles of the time since the previous frame started, though the closing frame takes longer than the opening one") {
  const double  sixtyHertzFrameMillis = 1000.0 / 60;
  SpeedMeter    meter(ONE_SECOND);
  RealTimePacer pacer;
  long long     cycles                = pacer.cyclesFor(0);
  meter.frameRan(cycles, 0, 8);
  for (int frame = 1; frame < 60; frame++) {
    const double startMillis = frame * sixtyHertzFrameMillis;
    cycles += pacer.cyclesFor(startMillis);
    CHECK(!meter.frameRan(cycles, startMillis, startMillis + 8));
  }
  cycles += pacer.cyclesFor(1000);

  CHECK(meter.frameRan(cycles, 1000, 1014));
  CHECK(meter.speed().realTimeRatio() == doctest::Approx(1).epsilon(0.000001));
  CHECK(!meter.speed().isBelowRealTime());
}
