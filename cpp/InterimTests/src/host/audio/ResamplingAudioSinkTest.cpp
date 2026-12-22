#include "doctest.h"

#include "audio/ResamplingAudioSink.hpp"

#include <vector>


static const int            DEVICE_RATE = 48000;
static const unsigned short HALF_UP     = 0140000;
static const unsigned short HALF_DOWN   = 0040000;

static std::vector<float> play(ResamplingAudioSink& sink, int frames) {
  std::vector<float> levels;
  for (int frame = 0; frame < frames; frame++) {
    levels.push_back(sink.nextLevel());
  }
  return levels;
}

TEST_CASE("ResamplingAudioSink hears a sample as unsigned 16 bits, as ContrAlto 2: 100000B is silence, 0 is -1, 177777B just under 1") {
  CHECK(ResamplingAudioSink::level(0100000) == 0.0f);
  CHECK(ResamplingAudioSink::level(0) == -1.0f);
  CHECK(ResamplingAudioSink::level(0177777) == 32767.0f / 32768.0f);
  CHECK(ResamplingAudioSink::level(0140000) == 0.5f);
}

TEST_CASE("ResamplingAudioSink plays silence before the Alto writes its first sample") {
  ResamplingAudioSink sink(DEVICE_RATE);

  CHECK(play(sink, 2) == std::vector<float>({0.0f, 0.0f}));
}

TEST_CASE("ResamplingAudioSink holds each sample from the cycle the Alto stored it in until the next one's, as the DAC holds its word: at 48 kHz a frame lasts 122.5 cycles, so a sample at cycle 1225 starts at the eleventh frame") {
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, HALF_UP);
  sink.writeSample(1225, HALF_DOWN);

  const std::vector<float> levels = play(sink, 12);
  CHECK(std::vector<float>(levels.begin(), levels.begin() + 10) == std::vector<float>(10, 0.5f));
  CHECK(levels[10] == -0.5f);
  CHECK(levels[11] == -0.5f);
}

TEST_CASE("ResamplingAudioSink plays at each frame the newest sample stored by the frame's cycle, and skips the ones stored between two frames") {
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, 0);
  sink.writeSample(50, 0177777);
  sink.writeSample(100, HALF_UP);
  sink.writeSample(200, HALF_DOWN);

  CHECK(play(sink, 3) == std::vector<float>({-1.0f, 0.5f, -0.5f}));
}

TEST_CASE("ResamplingAudioSink repeats the last sample, as the DAC holds it, while the Alto stores no more") {
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, HALF_UP);

  CHECK(play(sink, 3) == std::vector<float>({0.5f, 0.5f, 0.5f}));
}

TEST_CASE("ResamplingAudioSink keeps its newest samples when the Alto stores more than its queue holds: the oldest is dropped") {
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, HALF_UP);
  for (int cycle = 1; cycle <= ResamplingAudioSink::QUEUE_SAMPLES; cycle++) {
    sink.writeSample(cycle, HALF_DOWN);
  }

  CHECK(play(sink, 2) == std::vector<float>({0.0f, -0.5f}));
}

TEST_CASE("ResamplingAudioSink moves playback back to its latency, 0.1 s, before a sample stored in a cycle it has already played, as when the emulator falls behind real time: the sample before is held 4800 frames at 48 kHz") {
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, HALF_UP);
  play(sink, 20000);
  sink.writeSample(1000, HALF_DOWN);

  const std::vector<float> levels = play(sink, 4801);
  CHECK(levels.front() == 0.5f);
  CHECK(levels[4799] == 0.5f);
  CHECK(levels.back() == -0.5f);
}

TEST_CASE("ResamplingAudioSink drops the samples it queued for later cycles than a new one's, as when the room focuses an Alto whose cycles run behind: the new Alto is heard after its latency, not after the other's samples") {
  const long long     oneSecond = 5880000;
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(oneSecond, HALF_UP);
  sink.writeSample(oneSecond, HALF_UP);
  sink.writeSample(oneSecond / 2, HALF_DOWN);

  const std::vector<float> levels = play(sink, 4801);
  CHECK(levels[4799] == 0.0f);
  CHECK(levels.back() == -0.5f);
}

TEST_CASE("ResamplingAudioSink moves playback forward to its latency before a sample stored more than 0.25 s ahead of it, as the first sample of a program that starts playing long after the page: it holds the newest sample it skips") {
  const long long     oneSecond = 5880000;
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, HALF_UP);
  sink.writeSample(1000, 0);
  sink.writeSample(oneSecond, HALF_DOWN);

  const std::vector<float> levels = play(sink, 4801);
  CHECK(levels.front() == -1.0f);
  CHECK(levels[4799] == -1.0f);
  CHECK(levels.back() == -0.5f);
}

TEST_CASE("ResamplingAudioSink queues the 0.25 s it may trail the Alto of samples stored every 45 cycles, 131 kHz: ten times ST-72 Music's rate and nearly twice the Nova sawtooth's") {
  ResamplingAudioSink sink(DEVICE_RATE);
  sink.writeSample(0, HALF_UP);
  for (long long cycle = 45; cycle <= ResamplingAudioSink::MAX_LEAD_CYCLES; cycle += 45) {
    sink.writeSample(cycle, HALF_DOWN);
  }

  CHECK(play(sink, 1) == std::vector<float>({0.5f}));
}
