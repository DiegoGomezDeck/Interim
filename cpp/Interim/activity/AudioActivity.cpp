#include "AudioActivity.hpp"


AudioActivity::AudioActivity() :
  _samples(0),
  _lowest(0),
  _highest(0)
{
}

int AudioActivity::samples() const {
  return _samples;
}

int AudioActivity::swing() const {
  return _highest - _lowest;
}

void AudioActivity::countSample(unsigned short sample) {
  const int level = sample;
  if (_samples == 0 || level < _lowest) {
    _lowest = level;
  }
  if (_samples == 0 || level > _highest) {
    _highest = level;
  }
  _samples++;
}

void AudioActivity::clear() {
  _samples = 0;
  _lowest  = 0;
  _highest = 0;
}
