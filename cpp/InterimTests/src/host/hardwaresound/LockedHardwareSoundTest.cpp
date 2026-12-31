#include "doctest.h"

#include "hardwaresound/LockedHardwareSound.hpp"
#include "hardwaresound/RoomHardwareSound.hpp"

#include <algorithm>
#include <vector>


static const int DEVICE_RATE  = 48000;
static const int ALTOS        = 2;
static const int BLOCK_FRAMES = 512;

static std::vector<float> levelsOf(RoomHardwareSound* sound) {
  std::vector<float> levels;
  for (int frame = 0; frame < BLOCK_FRAMES; frame++) {
    levels.push_back(sound->nextLevel());
  }
  return levels;
}

static std::vector<float> mixedOver(LockedHardwareSound* sound, float level) {
  std::vector<float> levels(BLOCK_FRAMES, level);
  sound->mixInto(levels.data(), BLOCK_FRAMES);
  return levels;
}

TEST_CASE("LockedHardwareSound gives its RoomHardwareSound the noises of each Alto and mixes what it plays, the same levels the web plays") {
  RoomHardwareSound   web(ALTOS, DEVICE_RATE);
  RoomHardwareSound   iOS(ALTOS, DEVICE_RATE);
  LockedHardwareSound locked(ALTOS, &iOS);
  for (int alto = 0; alto < ALTOS; alto++) {
    web.noisesOf(alto)->writeNoise(1000, HardwareNoise::RUNNING, alto);
    locked.noisesOf(alto)->writeNoise(1000, HardwareNoise::RUNNING, alto);
  }
  web.focus(1);
  locked.focus(1);
  const std::vector<float> focused = levelsOf(&web);
  CHECK(mixedOver(&locked, 0) == focused);
  web.focus(0);
  locked.focus(0);
  CHECK(mixedOver(&locked, 0) == levelsOf(&web));
  CHECK(focused.back() != 0.0f);
}

TEST_CASE("LockedHardwareSound adds to the samples already in the block, within what a device can play") {
  RoomHardwareSound   sound(ALTOS, DEVICE_RATE);
  LockedHardwareSound locked(ALTOS, &sound);
  CHECK(mixedOver(&locked, 0.25f) == std::vector<float>(BLOCK_FRAMES, 0.25f));
  locked.noisesOf(0)->writeNoise(1000, HardwareNoise::RUNNING, 1);
  const std::vector<float> loud = mixedOver(&locked, 1);
  CHECK(*std::max_element(loud.begin(), loud.end()) == 1.0f);
}

TEST_CASE("LockedHardwareSound leaves the samples as they are while it is switched off") {
  RoomHardwareSound   sound(ALTOS, DEVICE_RATE);
  LockedHardwareSound locked(ALTOS, &sound);
  locked.noisesOf(0)->writeNoise(1000, HardwareNoise::RUNNING, 1);
  locked.switchTo(false);
  CHECK(mixedOver(&locked, 0.25f) == std::vector<float>(BLOCK_FRAMES, 0.25f));
  locked.switchTo(true);
  CHECK(mixedOver(&locked, 0.25f) != std::vector<float>(BLOCK_FRAMES, 0.25f));
}

TEST_CASE("LockedHardwareSound switches the fans and the motors of its RoomHardwareSound") {
  RoomHardwareSound   sound(ALTOS, DEVICE_RATE);
  LockedHardwareSound locked(ALTOS, &sound);
  locked.switchFansAndMotorsTo(false);
  CHECK_FALSE(sound.areFansAndMotorsOn());
  locked.switchFansAndMotorsTo(true);
  CHECK(sound.areFansAndMotorsOn());
}
