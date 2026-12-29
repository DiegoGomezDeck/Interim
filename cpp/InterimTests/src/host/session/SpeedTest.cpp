#include "doctest.h"

#include "session/Speed.hpp"


TEST_CASE("Speed is the cycles run per second") {
  const Speed speed(7100000, 2000, 120, 1200);

  CHECK(speed.cyclesPerSecond() == doctest::Approx(3550000));
}

TEST_CASE("Speed compares itself with a real Alto, one cycle every 170.068 ns, 5880000 a second (216339G sheet 14)") {
  CHECK(Speed(5880000, 1000, 60, 600).realTimeRatio() == doctest::Approx(1.0));
  CHECK(Speed(7114800, 1000, 60, 600).realTimeRatio() == doctest::Approx(1.21));
}

TEST_CASE("Speed is also the time a frame took to run and draw, on average") {
  const Speed speed(5882353, 1000, 60, 498);

  CHECK(speed.millisPerFrame() == doctest::Approx(8.3));
}

TEST_CASE("Speed is below real time when its ratio, to two decimals as shown, is below 1.00") {
  CHECK(Speed(5823529, 1000, 60, 600).isBelowRealTime());
  CHECK_FALSE(Speed(5864706, 1000, 60, 600).isBelowRealTime());
  CHECK_FALSE(Speed(5880000, 1000, 60, 600).isBelowRealTime());
  CHECK_FALSE(Speed(7117647, 1000, 60, 600).isBelowRealTime());
}

TEST_CASE("Speed keeps the cycles and the time it was measured over, for whoever sends it to another thread") {
  const Speed speed(5880000, 1000, 60, 600);
  CHECK(speed.cycles() == 5880000);
  CHECK(speed.millis() == 1000);
}

TEST_CASE("Speed measures again in the same object, and a copy keeps what it measured before") {
  Speed       speed(5880000, 1000, 60, 600);
  const Speed copy(speed);
  speed.measure(2940000, 500, 20, 400);
  CHECK(speed.cycles()         == 2940000);
  CHECK(speed.millis()         == 500);
  CHECK(speed.millisPerFrame() == 20);
  CHECK(copy.cycles()          == 5880000);
  CHECK(copy.millis()          == 1000);
  CHECK(copy.millisPerFrame()  == 10);
}
