#include "DiskSound.hpp"

#include <algorithm>
#include <cmath>


static const int SEED = 1;

DiskSound::DiskSound(const Waveform* tones, int framesPerSecond) :
  _tones(tones),
  _framesPerSecond(framesPerSecond),
  _air({ -52, -44, -42, -48, -49, -55, -63 }, SEED, framesPerSecond),
  _turn(0),
  _speed(0)
{
}

void DiskSound::startAtFullSpeed() {
  _speed = 1;
}

bool DiskSound::isStill() const {
  return _speed <= 0;
}

bool DiskSound::isAtFullSpeed() const {
  return _speed >= 1;
}

double DiskSound::next(bool isPowered) {
  if (isPowered) {
    _speed = std::min(1.0, _speed + (FASTEST - _speed) / (GAINING_SECONDS * _framesPerSecond));
  } else {
    _speed = std::max(0.0, _speed - TURNS_LOST_PER_SECOND / TURNS_PER_SECOND / _framesPerSecond);
  }
  _turn += _speed * TURNS_PER_SECOND / _framesPerSecond;
  _turn -= std::floor(_turn);
  return (_tones->at(_turn) + _air.next()) * _speed * _speed;
}
