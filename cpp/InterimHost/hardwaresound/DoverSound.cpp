#include "DoverSound.hpp"


static const int    SEED  = 2000;
static const double STILL = 0.001;

DoverSound::DoverSound(const AltoVoice& voice, int framesPerSecond) :
  _framesPerSecond(framesPerSecond),
  _air({ -35, -29, -30, -33.5, -44, -53, -64 }, voice.seedFrom(SEED), framesPerSecond),
  _speed(0)
{
}

bool DoverSound::isStill() const {
  return _speed < STILL;
}

double DoverSound::next(bool isPrinting) {
  _speed += ((isPrinting ? 1 : 0) - _speed) / ((isPrinting ? START_SECONDS : STOP_SECONDS) * _framesPerSecond);
  return _air.next() * _speed * _speed;
}
