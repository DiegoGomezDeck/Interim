#include "StampedSample.hpp"


StampedSample::StampedSample(long long cycle, unsigned short sample) :
  _cycle(cycle),
  _sample(sample)
{
}

void StampedSample::restamp(long long cycle, unsigned short sample) {
  _cycle  = cycle;
  _sample = sample;
}

long long StampedSample::cycle() const {
  return _cycle;
}

unsigned short StampedSample::sample() const {
  return _sample;
}
