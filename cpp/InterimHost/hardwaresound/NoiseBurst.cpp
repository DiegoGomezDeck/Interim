#include "NoiseBurst.hpp"

#include "SharedConversions.hpp"


NoiseBurst::NoiseBurst(long long firstFrame, int framesPerSecond) :
  _firstFrame(firstFrame),
  _framesPerSecond(framesPerSecond)
{
}

double NoiseBurst::secondsAt(long long frame) const {
  return SharedConversions::toDouble(frame - _firstFrame) / _framesPerSecond;
}

double NoiseBurst::loudness(long long frame) const {
  return frame < _firstFrame ? 0 : loudnessAt(secondsAt(frame));
}

bool NoiseBurst::isOver(long long frame) const {
  return secondsAt(frame) > seconds();
}
