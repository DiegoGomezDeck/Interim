#include "panels/SpeedBarsLayout.hpp"

#include "doctest.h"

#include "panels/SpeedBars.hpp"
#include "session/Speed.hpp"


static const PageSize CHART(119, 18);

static Speed speedAt(double realTimeRatio) {
  return Speed(static_cast<long long>(5880000 * realTimeRatio), 1000, 60, 600);
}

TEST_CASE("SpeedBarsLayout stands the bars on the bottom of the chart, 2 points wide and 1 apart, the newest at its end") {
  SpeedBars bars;
  bars.add(speedAt(0.5));
  bars.add(speedAt(1));
  const SpeedBarsLayout layout(CHART, bars);

  CHECK(layout.barFrame(0) == PageRect(114, 9, 2, 9));
  CHECK(layout.barFrame(1) == PageRect(117, 0, 2, 18));
}

TEST_CASE("SpeedBarsLayout starts its 40 bars at the start of the chart") {
  SpeedBars bars;
  for (int second = 0; second < 40; second++) {
    bars.add(speedAt(1));
  }

  CHECK(SpeedBarsLayout(CHART, bars).barFrame(0) == PageRect(0, 0, 2, 18));
}

TEST_CASE("SpeedBarsLayout shows the newest bars, the ones that fit in a shorter chart, and the dots at their average") {
  SpeedBars bars;
  bars.add(speedAt(0.1));
  bars.add(speedAt(0.5));
  bars.add(speedAt(1));
  const SpeedBarsLayout layout(PageSize(5, 18), bars);

  CHECK(layout.firstBar() == 1);
  CHECK(layout.barFrame(1) == PageRect(0, 9, 2, 9));
  CHECK(layout.averageY() == doctest::Approx(4.5));
}

TEST_CASE("SpeedBarsLayout shows all the bars there are in a chart with room for more") {
  SpeedBars bars;
  bars.add(speedAt(1));

  CHECK(SpeedBarsLayout(CHART, bars).firstBar() == 0);
}

TEST_CASE("SpeedBarsLayout puts the dots at the average of the bars") {
  SpeedBars bars;
  bars.add(speedAt(0.5));
  bars.add(speedAt(1));

  CHECK(SpeedBarsLayout(CHART, bars).averageY() == doctest::Approx(4.5));
}
