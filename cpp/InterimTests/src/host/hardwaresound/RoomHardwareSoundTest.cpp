#include "doctest.h"

#include "Listener.hpp"
#include "hardwaresound/RoomHardwareSound.hpp"


static const int ALTOS = 3;

static double loudnessOf(RoomHardwareSound* room, int running) {
  Listener listener;
  for (int frame = 0; frame < 60; frame++) {
    room->noisesOf(running)->writeNoise(frame * 98039LL, HardwareNoise::RUNNING, 1);
    listener.hear(room, 1.0 / 60);
  }
  return listener.loudness(0.5, 1);
}

TEST_CASE("RoomHardwareSound hears every Alto of the room, near the one that has the focus and further away the others") {
  RoomHardwareSound near(ALTOS, Listener::FRAMES_PER_SECOND);
  RoomHardwareSound away(ALTOS, Listener::FRAMES_PER_SECOND);
  near.focus(1);
  away.focus(1);
  const double focused = loudnessOf(&near, 1);
  const double other   = loudnessOf(&away, 2);
  CHECK(other > -80);
  CHECK(focused == doctest::Approx(other + 12).epsilon(0.05));
}

TEST_CASE("RoomHardwareSound sounds at first, and is silent while it is switched off") {
  RoomHardwareSound room(ALTOS, Listener::FRAMES_PER_SECOND);
  CHECK(room.isOn());
  CHECK(loudnessOf(&room, 0) > -80);
  room.switchTo(false);
  CHECK_FALSE(room.isOn());
  CHECK(loudnessOf(&room, 0) < -90);
  room.switchTo(true);
  CHECK(loudnessOf(&room, 0) > -80);
}
