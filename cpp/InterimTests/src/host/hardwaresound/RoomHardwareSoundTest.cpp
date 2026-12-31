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

TEST_CASE("RoomHardwareSound hears every Alto of the room, the one that has the focus a little louder than the others") {
  RoomHardwareSound chosen(ALTOS, Listener::FRAMES_PER_SECOND);
  RoomHardwareSound another(ALTOS, Listener::FRAMES_PER_SECOND);
  chosen.focus(1);
  another.focus(1);
  const double focused = loudnessOf(&chosen, 1);
  const double other   = loudnessOf(&another, 2);
  CHECK(other > -80);
  CHECK(focused == doctest::Approx(other + 3).epsilon(0.03));
}

TEST_CASE("RoomHardwareSound adds its Altos as machines that differ, each with its own noise, and not as one sound repeated") {
  RoomHardwareSound alone(ALTOS, Listener::FRAMES_PER_SECOND);
  RoomHardwareSound all(ALTOS, Listener::FRAMES_PER_SECOND);
  Listener          listener;
  for (int frame = 0; frame < 180; frame++) {
    for (int alto = 0; alto < ALTOS; alto++) {
      all.noisesOf(alto)->writeNoise(frame * 98039LL, HardwareNoise::RUNNING, 1);
    }
    listener.hear(&all, 1.0 / 60);
  }
  CHECK(listener.loudness(1, 3) == doctest::Approx(loudnessOf(&alone, 0) + 3).epsilon(0.05));
}

TEST_CASE("RoomHardwareSound hears the fans and the motors of its Altos at first, and not while they are switched off") {
  RoomHardwareSound room(ALTOS, Listener::FRAMES_PER_SECOND);
  CHECK(room.areFansAndMotorsOn());
  room.switchFansAndMotorsTo(false);
  CHECK_FALSE(room.areFansAndMotorsOn());
  CHECK(room.isOn());
  loudnessOf(&room, 1);
  CHECK(loudnessOf(&room, 1) < -90);
  room.switchFansAndMotorsTo(true);
  loudnessOf(&room, 1);
  CHECK(loudnessOf(&room, 1) > -80);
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
