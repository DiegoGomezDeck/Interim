#include "doctest.h"

#include "audio/PlaybackClock.hpp"


static void advance(PlaybackClock& clock, int frames) {
  for (int frame = 0; frame < frames; frame++) {
    clock.advance();
  }
}

TEST_CASE("PlaybackClock starts its first frame at the Alto's cycle 0") {
  const PlaybackClock clock(48000);

  CHECK(clock.cycle() == 0);
}

TEST_CASE("PlaybackClock advances a device frame of 48 kHz by the Alto cycles of 170.068 ns it lasts, 122.5, in whole cycles reached (216339G sheet 14)") {
  PlaybackClock clock(48000);

  advance(clock, 1);
  CHECK(clock.cycle() == 122);
  advance(clock, 1);
  CHECK(clock.cycle() == 245);
}

TEST_CASE("PlaybackClock does not drift: a second of 48000 frames lasts the Alto's 5880000 cycles, and 17 seconds 99960000 (216339G sheet 14), where ContrAlto 2's 170 ns make them 5882352.9 and 100000000") {
  PlaybackClock clock(48000);

  advance(clock, 48000);
  CHECK(clock.cycle() == 5880000);
  advance(clock, 16 * 48000);
  CHECK(clock.cycle() == 99960000);
}

TEST_CASE("PlaybackClock moves to a cycle and advances from it") {
  PlaybackClock clock(48000);
  advance(clock, 1);

  clock.moveTo(1000);
  CHECK(clock.cycle() == 1000);
  advance(clock, 2);
  CHECK(clock.cycle() == 1245);
}
