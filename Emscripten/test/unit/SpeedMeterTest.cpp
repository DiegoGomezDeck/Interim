#include "doctest.h"

#include "Speed.hpp"
#include "SpeedMeter.hpp"


static const double ONE_SECOND = 1000;

TEST_CASE("SpeedMeter has no Speed until a second has passed since the first frame") {
  SpeedMeter meter(ONE_SECOND);

  CHECK(!meter.frameRan(100000, 0));
  CHECK(!meter.frameRan(200000, 500));
  CHECK(!meter.frameRan(300000, 999));
}

TEST_CASE("SpeedMeter measures the cycles and time since the first frame") {
  SpeedMeter meter(ONE_SECOND);
  meter.frameRan(100000, 0);

  CHECK(meter.frameRan(6100000, 1000));
  CHECK(meter.speed().cyclesPerSecond() == doctest::Approx(6000000));
}

TEST_CASE("SpeedMeter starts a new second after each Speed") {
  SpeedMeter meter(ONE_SECOND);
  meter.frameRan(100000, 0);
  meter.frameRan(6100000, 1000);

  CHECK(!meter.frameRan(9100000, 1500));
  CHECK(meter.frameRan(12100000, 2000));
  CHECK(meter.speed().cyclesPerSecond() == doctest::Approx(6000000));
}
