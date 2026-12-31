#include "StrikeBurst.hpp"

#include "hardwaresound/SoundMath.hpp"


StrikeBurst::StrikeBurst(double decibels, double ringSeconds, long long firstFrame, int framesPerSecond) :
  NoiseBurst(firstFrame, framesPerSecond),
  _loudness(SoundMath::decibels(decibels)),
  _ringSeconds(ringSeconds)
{
}

double StrikeBurst::loudnessAt(double second) const {
  return _loudness * SoundMath::fall(second, _ringSeconds);
}

double StrikeBurst::seconds() const {
  return 8 * _ringSeconds;
}
