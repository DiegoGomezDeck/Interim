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
  sink.writeSample(0140000);
  sink.writeSample(0040000);

  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == -0.5f);
}

TEST_CASE("ResamplingAudioSink holds each sample for two frames of a device of 26 kHz, twice the DAC's rate") {
  ResamplingAudioSink sink(2 * ResamplingAudioSink::SAMPLES_PER_SECOND);
  sink.writeSample(0140000);
  sink.writeSample(0040000);

  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == 0.5f);
  CHECK(sink.nextLevel() == -0.5f);
  CHECK(sink.nextLevel() == -0.5f);
}
