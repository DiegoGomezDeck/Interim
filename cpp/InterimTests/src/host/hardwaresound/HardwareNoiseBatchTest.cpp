#include "doctest.h"

#include "hardwaresound/HardwareNoiseBatch.hpp"

#include <vector>


TEST_CASE("HardwareNoiseBatch keeps the noises written to it, each with its cycle and its size, in the order they came, for a Web Worker to send the page at the end of a frame") {
  HardwareNoiseBatch batch;
  CHECK(batch.isEmpty());
  batch.writeNoise(1000, HardwareNoise::SEEK, 26);
  batch.writeNoise(1170, HardwareNoise::RUNNING, 1);
  CHECK_FALSE(batch.isEmpty());
  CHECK(batch.cycles() == std::vector<long long>{ 1000, 1170 });
  CHECK(batch.noises() == std::vector<HardwareNoise>{ HardwareNoise::SEEK, HardwareNoise::RUNNING });
  CHECK(batch.sizes() == std::vector<int>{ 26, 1 });
}

TEST_CASE("HardwareNoiseBatch cleared is empty again, and keeps what is written after") {
  HardwareNoiseBatch batch;
  batch.writeNoise(1000, HardwareNoise::SEEK, 26);
  batch.clear();
  CHECK(batch.isEmpty());
  batch.writeNoise(2000, HardwareNoise::STRIKE, 1);
  CHECK(batch.cycles() == std::vector<long long>{ 2000 });
  CHECK(batch.noises() == std::vector<HardwareNoise>{ HardwareNoise::STRIKE });
  CHECK(batch.sizes() == std::vector<int>{ 1 });
}
