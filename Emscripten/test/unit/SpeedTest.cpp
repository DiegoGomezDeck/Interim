#include "doctest.h"

#include "Speed.hpp"


TEST_CASE("Speed is the cycles run per second") {
  const Speed speed(7100000, 2000);

  CHECK(speed.cyclesPerSecond() == doctest::Approx(3550000));
}

TEST_CASE("Speed compares itself with a real Alto, one cycle every 170 ns") {
  CHECK(Speed(5882353, 1000).realTimeRatio() == doctest::Approx(1.0));
  CHECK(Speed(7117647, 1000).realTimeRatio() == doctest::Approx(1.21));
}
