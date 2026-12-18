#include "AudioActivity.hpp"


AudioActivity::AudioActivity() :
  _samples(0)
{
}

int AudioActivity::samples() const {
  return _samples;
}

void AudioActivity::countSample() {
  _samples++;
}

void AudioActivity::clear() {
  _samples = 0;
}
