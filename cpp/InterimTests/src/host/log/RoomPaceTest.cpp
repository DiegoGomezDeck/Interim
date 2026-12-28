#include "doctest.h"

#include "fakes/MillisClockFake.hpp"
#include "log/RoomPace.hpp"
#include "session/Speed.hpp"


static const Speed IN_REAL_TIME(5880000, 1000, 60, 600);
static const Speed LATE(4586400, 1000, 60, 600);
static const Speed LATER(2940000, 1000, 60, 600);

static bool runs(RoomPace* pace, MillisClockFake* clock, int machine, const Speed& speed, int fromSecond, int toSecond) {
  bool turned = false;
  for (int second = fromSecond; second <= toSecond; second++) {
    clock->setNowMillis(second * 1000);
    turned = pace->ran(machine, speed);
  }
  return turned;
}

TEST_CASE("RoomPace turns slow once, when an Alto has been below real time for 10 seconds") {
  MillisClockFake clock;
  RoomPace        pace(&clock);
  CHECK_FALSE(runs(&pace, &clock, 0, LATE, 5, 14));
  CHECK_FALSE(pace.isSlow());
  CHECK(runs(&pace, &clock, 0, LATE, 15, 15));
  CHECK(pace.isSlow());
  CHECK_FALSE(runs(&pace, &clock, 0, LATE, 16, 60));
}

TEST_CASE("RoomPace does not turn slow for an Alto that catches up within 10 seconds") {
  MillisClockFake clock;
  RoomPace        pace(&clock);
  runs(&pace, &clock, 0, LATE, 1, 10);
  runs(&pace, &clock, 0, IN_REAL_TIME, 11, 11);
  CHECK_FALSE(runs(&pace, &clock, 0, LATE, 12, 21));
  CHECK_FALSE(pace.isSlow());
}

TEST_CASE("RoomPace turns back once every Alto has been in real time for 10 seconds, and tells how long it was slow") {
  MillisClockFake clock;
  RoomPace        pace(&clock);
  runs(&pace, &clock, 0, LATE, 1, 42);
  runs(&pace, &clock, 1, LATE, 42, 42);
  CHECK_FALSE(runs(&pace, &clock, 0, IN_REAL_TIME, 43, 60));
  CHECK(pace.isSlow());
  runs(&pace, &clock, 1, IN_REAL_TIME, 61, 61);
  CHECK(runs(&pace, &clock, 0, IN_REAL_TIME, 71, 71));
  CHECK_FALSE(pace.isSlow());
  CHECK(pace.slowMillis() == 60000);
}

TEST_CASE("RoomPace gives the speed of the slowest Alto") {
  MillisClockFake clock;
  RoomPace        pace(&clock);
  pace.ran(0, LATER);
  pace.ran(1, LATE);
  pace.ran(2, IN_REAL_TIME);
  CHECK(pace.slowest().realTimeRatio() == LATER.realTimeRatio());
}

TEST_CASE("RoomPace leaves out an Alto that stopped until it starts again") {
  MillisClockFake clock;
  RoomPace        pace(&clock);
  pace.stopped(0);
  CHECK_FALSE(runs(&pace, &clock, 0, LATE, 1, 60));
  pace.started(0);
  CHECK(runs(&pace, &clock, 0, LATE, 61, 71));
}

TEST_CASE("RoomPace forgets that an Alto was late when it stops") {
  MillisClockFake clock;
  RoomPace        pace(&clock);
  runs(&pace, &clock, 0, LATE, 1, 5);
  pace.stopped(0);
  CHECK_FALSE(runs(&pace, &clock, 1, IN_REAL_TIME, 6, 60));
  CHECK_FALSE(pace.isSlow());
}
