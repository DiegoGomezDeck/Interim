#include "doctest.h"

#include "audio/LockedAudioSink.hpp"
#include "audio/ResamplingAudioSink.hpp"
#include "audio/StampedSample.hpp"

#include <vector>


static const int       DEVICE_RATE        = 48000;
static const int       WEB_FRAMES         = 800;
static const int       IOS_BLOCK_FRAMES   = 512;
static const int       BURSTS             = 120;
static const int       SAMPLES_PER_BURST  = 218;
static const int       SAMPLE_CYCLES      = 449;
static const long long FIRST_SAMPLE_CYCLE = 460070146;

static std::vector<StampedSample> sawtoothBurst(int burst) {
  std::vector<StampedSample> samples;
  for (int index = 0; index < SAMPLES_PER_BURST; index++) {
    const int number = burst * SAMPLES_PER_BURST + index;
    samples.push_back({FIRST_SAMPLE_CYCLE + (long long) number * SAMPLE_CYCLES, (unsigned short) (number * 0401)});
  }
  return samples;
}

static std::vector<float> playOnTheWeb(ResamplingAudioSink& sink, int frames) {
  std::vector<float> levels;
  for (int frame = 0; frame < frames; frame++) {
    levels.push_back(sink.nextLevel());
  }
  return levels;
}

static std::vector<float> playOnIOS(LockedAudioSink& sink, int frames) {
  std::vector<float> levels((size_t) frames);
  for (int first = 0; first < frames; first += IOS_BLOCK_FRAMES) {
    const int block = first + IOS_BLOCK_FRAMES <= frames ? IOS_BLOCK_FRAMES : frames - first;
    sink.render(levels.data() + first, block);
  }
  return levels;
}

TEST_CASE("LockedAudioSink gives its ResamplingAudioSink the same stamped samples the web host gives its own, and renders in the blocks an AVAudioEngine asks for the same levels the web host plays frame by frame") {
  ResamplingAudioSink web(DEVICE_RATE);
  ResamplingAudioSink iOS(DEVICE_RATE);
  LockedAudioSink     locked(&iOS);
  std::vector<float>  webLevels;
  std::vector<float>  iOSLevels;
  for (int burst = 0; burst < BURSTS; burst++) {
    for (const StampedSample& stamped : sawtoothBurst(burst)) {
      web.writeSample(stamped.cycle(), stamped.sample());
      locked.writeSample(stamped.cycle(), stamped.sample());
    }
    const std::vector<float> webBurst = playOnTheWeb(web, WEB_FRAMES);
    const std::vector<float> iOSBurst = playOnIOS(locked, WEB_FRAMES);
    webLevels.insert(webLevels.end(), webBurst.begin(), webBurst.end());
    iOSLevels.insert(iOSLevels.end(), iOSBurst.begin(), iOSBurst.end());
  }
  CHECK(iOSLevels == webLevels);
  CHECK(webLevels.front() == 0.0f);
  CHECK(webLevels.back() != 0.0f);
}

TEST_CASE("LockedAudioSink renders exactly the frames asked for, so it never writes past the buffer an AVAudioEngine gives it") {
  const float         untouched = 2.0f;
  const int           frames    = 3;
  ResamplingAudioSink sink(DEVICE_RATE);
  LockedAudioSink     locked(&sink);
  std::vector<float>  levels(frames + 1, untouched);
  locked.render(levels.data(), frames);
  CHECK(levels == std::vector<float>({0.0f, 0.0f, 0.0f, untouched}));
}
