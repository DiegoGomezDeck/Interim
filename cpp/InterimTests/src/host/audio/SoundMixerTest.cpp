#include "doctest.h"

#include "audio/ResamplingAudioSink.hpp"
#include "audio/SoundMixer.hpp"
#include "fakes/SoundSourceFake.hpp"


TEST_CASE("SoundMixer without sources is silent") {
  SoundMixer mixer({});
  CHECK(mixer.nextLevel() == 0.0f);
}

TEST_CASE("SoundMixer adds the next level of each of its sources") {
  SoundSourceFake loudspeaker({0.25f, -0.5f});
  SoundSourceFake disk({0.5f, 0.25f});
  SoundMixer      mixer({&loudspeaker, &disk});
  CHECK(mixer.nextLevel() == 0.75f);
  CHECK(mixer.nextLevel() == -0.25f);
}

TEST_CASE("SoundMixer keeps the sum of loud sources between -1 and 1, the levels that a host can play") {
  SoundSourceFake loudspeaker({0.75f, -0.75f});
  SoundSourceFake disk({0.5f, -0.5f});
  SoundMixer      mixer({&loudspeaker, &disk});
  CHECK(mixer.nextLevel() == 1.0f);
  CHECK(mixer.nextLevel() == -1.0f);
}

TEST_CASE("SoundMixer plays what the Alto writes to its DAC, held by a ResamplingAudioSink, over the sound of a device") {
  const int            deviceRate = 48000;
  const unsigned short halfUp     = 0140000;
  ResamplingAudioSink  dac(deviceRate);
  SoundSourceFake      disk({0.25f});
  SoundMixer           mixer({&dac, &disk});
  dac.writeSample(0, halfUp);
  CHECK(mixer.nextLevel() == 0.75f);
}
