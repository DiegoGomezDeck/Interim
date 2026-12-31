#include "FanSound.hpp"

#include <cmath>


static const int    SEED  = 1000;
static const double STILL = 0.001;

FanSound::FanSound(const Waveform* tones, const AltoVoice& voice, int framesPerSecond) :
  _tones(tones),
  _framesPerSecond(framesPerSecond),
  _pace(voice.pace()),
  _air({ -53, -47, -47, -51, -53, -59, -65 }, voice.seedFrom(SEED), framesPerSecond),
  _turn(voice.firstTurn()),
  _speed(0)
{
}

void FanSound::startAtFullSpeed() {
  _speed = 1;
}

bool FanSound::isStill() const {
  return _speed < STILL;
}

double FanSound::next(bool isPowered) {
  _speed += ((isPowered ? 1 : 0) - _speed) / (START_SECONDS * _framesPerSecond);
  _turn += _speed * _pace / _framesPerSecond;
  _turn -= std::floor(_turn);
  return (_tones->at(_turn) + _air.next()) * _speed * _speed;
}
