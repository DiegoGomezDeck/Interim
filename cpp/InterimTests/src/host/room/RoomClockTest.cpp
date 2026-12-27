#include "doctest.h"

#include "fakes/MillisClockFake.hpp"
#include "room/RoomClock.hpp"
#include "session/RealTimePacer.hpp"


static const double FRAME_MILLIS      = 10;
static const double CALL_MILLIS       = 600000;
static const int    CYCLES_OF_A_FRAME = 58800;

TEST_CASE("RoomClock tells the time of the host's clock until the room is paused") {
  MillisClockFake host;
  RoomClock       clock(&host);
  host.setNowMillis(5000);
  CHECK_FALSE(clock.isPaused());
  CHECK(clock.nowMillis() == 5000);
}

TEST_CASE("RoomClock stands still while the room is paused, and goes on from the time it stopped at") {
  MillisClockFake host;
  RoomClock       clock(&host);
  host.setNowMillis(5000);
  clock.pause();
  host.setNowMillis(5000 + CALL_MILLIS);
  CHECK(clock.isPaused());
  CHECK(clock.nowMillis() == 5000);
  clock.resume();
  CHECK_FALSE(clock.isPaused());
  CHECK(clock.nowMillis() == 5000);
  host.setNowMillis(5000 + CALL_MILLIS + FRAME_MILLIS);
  CHECK(clock.nowMillis() == 5000 + FRAME_MILLIS);
}

TEST_CASE("RoomClock adds up its pauses, and a second pause or resume in a row changes nothing") {
  MillisClockFake host;
  RoomClock       clock(&host);
  clock.resume();
  clock.pause();
  host.setNowMillis(100);
  clock.pause();
  CHECK(clock.nowMillis() == 0);
  clock.resume();
  clock.resume();
  host.setNowMillis(130);
  CHECK(clock.nowMillis() == 30);
  clock.pause();
  host.setNowMillis(1000);
  clock.resume();
  CHECK(clock.nowMillis() == 30);
}

TEST_CASE("RoomClock makes a pacer owe nothing for a pause: after ten minutes the next frame runs the cycles of one frame") {
  MillisClockFake host;
  RoomClock       clock(&host);
  RealTimePacer   pacer;
  pacer.cyclesFor(clock.nowMillis());
  clock.pause();
  host.setNowMillis(CALL_MILLIS);
  clock.resume();
  CHECK(pacer.cyclesFor(clock.nowMillis()) == 0);
  host.setNowMillis(CALL_MILLIS + FRAME_MILLIS);
  CHECK(pacer.cyclesFor(clock.nowMillis()) == CYCLES_OF_A_FRAME);
}
