#include "HardwareNoiseBatch.hpp"


HardwareNoiseBatch::HardwareNoiseBatch() :
  _cycles(),
  _noises(),
  _sizes()
{
}

void HardwareNoiseBatch::writeNoise(long long cycle, HardwareNoise noise, int size) {
  _cycles.push_back(cycle);
  _noises.push_back(noise);
  _sizes.push_back(size);
}

bool HardwareNoiseBatch::isEmpty() const {
  return _cycles.empty();
}

const std::vector<long long>& HardwareNoiseBatch::cycles() const {
  return _cycles;
}

const std::vector<HardwareNoise>& HardwareNoiseBatch::noises() const {
  return _noises;
}

const std::vector<int>& HardwareNoiseBatch::sizes() const {
  return _sizes;
}

void HardwareNoiseBatch::clear() {
  _cycles.clear();
  _noises.clear();
  _sizes.clear();
}
