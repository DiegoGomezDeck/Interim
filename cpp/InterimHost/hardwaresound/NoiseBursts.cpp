#include "NoiseBursts.hpp"


static const int OLDEST = 0;

NoiseBursts::NoiseBursts(const std::vector<double>& decibels, int seed, int framesPerSecond) :
  _noise(decibels, seed, framesPerSecond),
  _bursts()
{
}

NoiseBursts::~NoiseBursts() {
  forgetAll();
}

void NoiseBursts::forgetAll() {
  for (const NoiseBurst* burst : _bursts) {
    delete burst;
  }
  _bursts.clear();
}

void NoiseBursts::add(NoiseBurst* burst) {
  _bursts.push_back(burst);
}

double NoiseBursts::next(long long frame) {
  if (_bursts.empty()) {
    return 0;
  }
  double loudness = 0;
  for (const NoiseBurst* burst : _bursts) {
    loudness += burst->loudness(frame);
  }
  forgetThoseOver(frame);
  return _noise.next() * loudness;
}

void NoiseBursts::forgetThoseOver(long long frame) {
  while (!_bursts.empty() && _bursts[OLDEST]->isOver(frame)) {
    delete _bursts[OLDEST];
    _bursts.erase(_bursts.begin() + OLDEST);
  }
}
