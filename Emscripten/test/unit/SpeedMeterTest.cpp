#include "doctest.h"

#include "Speed.hpp"
#include "SpeedMeter.hpp"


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
