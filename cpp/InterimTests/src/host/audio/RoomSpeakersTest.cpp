#include "doctest.h"

#include "audio/LockedRoomSpeakers.hpp"
#include "audio/ResamplingAudioSink.hpp"
#include "audio/RoomSpeakers.hpp"

#include <vector>


static const int            ALTOS       = 3;
static const int            DEVICE_RATE = 48000;
static const int            FRAMES      = DEVICE_RATE / 4;
static const unsigned short HALF_UP     = 0140000;
static const float          UNTOUCHED   = 2.0f;

static float levelOnceHeard(RoomSpeakers* room) {
  float level = 0;
  for (int frame = 0; frame < FRAMES; frame++) {
    level = room->nextLevel();
  }
  return level;
}

TEST_CASE("RoomSpeakers hears the programs of every Alto of the room, the one that has the focus 3 dB louder than the others") {
  RoomSpeakers chosen(ALTOS, DEVICE_RATE);
  RoomSpeakers another(ALTOS, DEVICE_RATE);
  chosen.focus(1);
  another.focus(1);
  chosen.speakerOf(1)->writeSample(0, HALF_UP);
  another.speakerOf(2)->writeSample(0, HALF_UP);
  CHECK(levelOnceHeard(&chosen) == 0.5f);
  CHECK(levelOnceHeard(&another) == doctest::Approx(0.354).epsilon(0.01));
}

TEST_CASE("RoomSpeakers adds what two Altos play at once, each from its own cycle") {
  RoomSpeakers room(ALTOS, DEVICE_RATE);
  room.speakerOf(0)->writeSample(0, HALF_UP);
  room.speakerOf(1)->writeSample(7000000000LL, HALF_UP);
  CHECK(levelOnceHeard(&room) == doctest::Approx(0.854).epsilon(0.01));
}

TEST_CASE("RoomSpeakers starts with the first Alto as the one that has the focus, as the room does") {
  RoomSpeakers room(ALTOS, DEVICE_RATE);
  room.speakerOf(0)->writeSample(0, HALF_UP);
  CHECK(levelOnceHeard(&room) == 0.5f);
}

TEST_CASE("LockedRoomSpeakers gives its RoomSpeakers the samples of each Alto and the focus, and renders the same levels the web plays") {
  RoomSpeakers       web(ALTOS, DEVICE_RATE);
  RoomSpeakers       iOS(ALTOS, DEVICE_RATE);
  LockedRoomSpeakers locked(ALTOS, &iOS);
  std::vector<float> webLevels;
  std::vector<float> iOSLevels((size_t) FRAMES);
  for (int alto = 0; alto < ALTOS; alto++) {
    const unsigned short sample = (unsigned short) (0110000 + alto * 01000);
    web.speakerOf(alto)->writeSample(ResamplingAudioSink::LATENCY_CYCLES, sample);
    locked.speakerOf(alto)->writeSample(ResamplingAudioSink::LATENCY_CYCLES, sample);
  }
  web.focus(2);
  locked.focus(2);
  for (int frame = 0; frame < FRAMES; frame++) {
    webLevels.push_back(web.nextLevel());
  }
  locked.render(iOSLevels.data(), FRAMES);
  CHECK(iOSLevels == webLevels);
  CHECK(iOSLevels.back() != 0.0f);
}

TEST_CASE("LockedRoomSpeakers renders exactly the frames asked for, within what a device can play") {
  RoomSpeakers       speakers(ALTOS, DEVICE_RATE);
  LockedRoomSpeakers locked(ALTOS, &speakers);
  std::vector<float> levels((size_t) FRAMES + 1, UNTOUCHED);
  for (int alto = 0; alto < ALTOS; alto++) {
    locked.speakerOf(alto)->writeSample(0, 0177777);
  }
  locked.render(levels.data(), FRAMES);
  CHECK(levels[FRAMES - 1] == 1.0f);
  CHECK(levels[FRAMES] == UNTOUCHED);
}
