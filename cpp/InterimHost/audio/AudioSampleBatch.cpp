#include "AudioSampleBatch.hpp"


AudioSampleBatch::AudioSampleBatch() :
  _cycles(),
  _samples()
{
}

void AudioSampleBatch::writeSample(long long cycle, unsigned short sample) {
  _cycles.push_back(cycle);
  _samples.push_back(sample);
}

bool AudioSampleBatch::isEmpty() const {
  return _cycles.empty();
}

const std::vector<long long>& AudioSampleBatch::cycles() const {
  return _cycles;
}

const std::vector<unsigned short>& AudioSampleBatch::samples() const {
  return _samples;
}

void AudioSampleBatch::clear() {
  _cycles.clear();
  _samples.clear();
}
