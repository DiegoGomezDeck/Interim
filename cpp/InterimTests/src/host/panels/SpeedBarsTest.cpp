#include "doctest.h"

#include "panels/SpeedBars.hpp"
#include "session/Speed.hpp"


static const double REAL_CYCLES_PER_SECOND = 5880000;

static Speed speedAt(double realTimeRatio) {
  return Speed(static_cast<long long>(REAL_CYCLES_PER_SECOND * realTimeRatio), 1000, 60, 600);
}

TEST_CASE("SpeedBars has no bar until an Alto measures its Speed") {
  const SpeedBars bars;

  CHECK(bars.size() == 0);
  CHECK(bars.averageHeightFrom(0) == 0);
}

TEST_CASE("SpeedBars has a bar for each Speed, the oldest first, as high as its part of real time") {
  SpeedBars bars;
  bars.add(speedAt(0.5));
  bars.add(speedAt(0.75));

  CHECK(bars.size() == 2);
  CHECK(bars.heightOf(0) == doctest::Approx(0.5));
  CHECK(bars.heightOf(1) == doctest::Approx(0.75));
}

TEST_CASE("SpeedBars has no bar higher than real time") {
  SpeedBars bars;
  bars.add(speedAt(1.21));

  CHECK(bars.heightOf(0) == 1);
}

TEST_CASE("SpeedBars tells the bars below real time, as the Speed of each one does") {
  SpeedBars bars;
  bars.add(speedAt(0.99));
  bars.add(speedAt(1));

  CHECK(bars.isBelowRealTime(0));
  CHECK_FALSE(bars.isBelowRealTime(1));
}

TEST_CASE("SpeedBars keeps the bars of the last 40 Speeds") {
  SpeedBars bars;
  bars.add(speedAt(0.25));
  for (int second = 0; second < 39; second++) {
    bars.add(speedAt(1));
  }
  CHECK(bars.size() == 40);
  CHECK(bars.heightOf(0) == doctest::Approx(0.25));

  bars.add(speedAt(0.5));

  CHECK(bars.size() == 40);
  CHECK(bars.heightOf(0) == 1);
  CHECK(bars.heightOf(39) == doctest::Approx(0.5));
}

TEST_CASE("SpeedBars averages the heights of its bars from one to the newest") {
  SpeedBars bars;
  bars.add(speedAt(0.1));
  bars.add(speedAt(0.5));
  bars.add(speedAt(1));

  CHECK(bars.averageHeightFrom(1) == doctest::Approx(0.75));
  CHECK(bars.averageHeightFrom(2) == 1);
}

TEST_CASE("SpeedBars has no bar once cleared, and starts again with the next speed") {
  SpeedBars bars;
  bars.add(Speed(5880000, 1000, 60, 600));
  bars.clear();
  CHECK(bars.size() == 0);
  bars.add(Speed(5880000, 1000, 60, 600));
  CHECK(bars.size() == 1);
}
