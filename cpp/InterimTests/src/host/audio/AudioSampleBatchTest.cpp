#include "doctest.h"

#include "audio/AudioSampleBatch.hpp"

#include <vector>


TEST_CASE("AudioSampleBatch keeps the samples written to it, each with its cycle, in the order they came, for a Web Worker to send the page at the end of a frame") {
  AudioSampleBatch batch;
  CHECK(batch.isEmpty());
  batch.writeSample(1000, 0100000);
  batch.writeSample(1170, 0123456);
  CHECK_FALSE(batch.isEmpty());
  CHECK(batch.cycles() == std::vector<long long>{ 1000, 1170 });
  CHECK(batch.samples() == std::vector<unsigned short>{ 0100000, 0123456 });
}

TEST_CASE("AudioSampleBatch cleared is empty again, and keeps what is written after") {
  AudioSampleBatch batch;
  batch.writeSample(1000, 0100000);
  batch.clear();
  CHECK(batch.isEmpty());
  batch.writeSample(2000, 0111111);
  CHECK(batch.cycles() == std::vector<long long>{ 2000 });
  CHECK(batch.samples() == std::vector<unsigned short>{ 0111111 });
}
