#include "doctest.h"

#include "ResamplingAudioSink.hpp"


TEST_CASE("ResamplingAudioSink hears a sample as unsigned 16 bits, as ContrAlto 2: 100000B is silence, 0 is -1, 177777B just under 1") {
  CHECK(ResamplingAudioSink::level(0100000) == 0.0f);
  CHECK(ResamplingAudioSink::level(0) == -1.0f);
  CHECK(ResamplingAudioSink::level(0177777) == 32767.0f / 32768.0f);
  CHECK(ResamplingAudioSink::level(0140000) == 0.5f);
}

TEST_CASE("ResamplingAudioSink plays silence before the Alto writes its first sample") {
  ResamplingAudioSink sink(48000);

  CHECK(sink.nextLevel() == 0.0f);
  CHECK(sink.nextLevel() == 0.0f);
}

TEST_CASE("ResamplingAudioSink plays the samples in the order the Alto wrote them, one a frame to a device of 13 kHz, the DAC's rate") {
  ResamplingAudioSink sink(ResamplingAudioSink::SAMPLES_PER_SECOND);
  sink.writeSample(0, 0140000);
  sink.writeSample(0, 0040000);

  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == -0.5f);
}

TEST_CASE("ResamplingAudioSink holds each sample for two frames of a device of 26 kHz, twice the DAC's rate") {
  ResamplingAudioSink sink(2 * ResamplingAudioSink::SAMPLES_PER_SECOND);
  sink.writeSample(0, 0140000);
  sink.writeSample(0, 0040000);

  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == -0.5f);
  CHECK(sink.nextLevel() == -0.5f);
}

TEST_CASE("ResamplingAudioSink plays 13 samples in 48 frames of a device of 48 kHz") {
  const unsigned short thirteenth = 0140000;
  const unsigned short fourteenth = 0040000;
  ResamplingAudioSink  sink(48000);
  for (int sample = 1; sample < 13; sample++) {
    sink.writeSample(0, 0100000);
  }
  sink.writeSample(0, thirteenth);
  sink.writeSample(0, fourteenth);
  for (int frame = 0; frame < 47; frame++) {
    sink.nextLevel();
  }

  CHECK(sink.nextLevel() == ResamplingAudioSink::level(thirteenth));
  CHECK(sink.nextLevel() == ResamplingAudioSink::level(fourteenth));
}

TEST_CASE("ResamplingAudioSink repeats the last sample, as ContrAlto 2, when the Alto has written no more") {
  ResamplingAudioSink sink(ResamplingAudioSink::SAMPLES_PER_SECOND);
  sink.writeSample(0, 0140000);
  sink.nextLevel();

  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == 0.5f);
}

TEST_CASE("ResamplingAudioSink keeps the newest half second, 6500 samples, when the Alto writes faster than the device plays") {
  const int           halfSecond = ResamplingAudioSink::SAMPLES_PER_SECOND / 2;
  ResamplingAudioSink sink(ResamplingAudioSink::SAMPLES_PER_SECOND);
  sink.writeSample(0, 0);
  sink.writeSample(0, 0140000);
  for (int sample = 2; sample <= halfSecond; sample++) {
    sink.writeSample(0, 0100000);
  }

  CHECK(sink.nextLevel() == 0.5f);
}
