#include "SeekBurst.hpp"

#include "hardwaresound/SoundMath.hpp"

#include <algorithm>
#include <cmath>


SeekBurst::SeekBurst(int tracks, double travelSeconds, long long firstFrame, int framesPerSecond) :
  NoiseBurst(firstFrame, framesPerSecond),
  _risingSeconds(travelSeconds * 0.6),
  _travelSeconds(travelSeconds),
  _loudness(1.1 * std::min(LOUDEST, std::sqrt(tracks / LOUDEST_MEASURED_TRACKS)))
{
}

double SeekBurst::loudnessAt(double second) const {
  const double moving = std::sin(SoundMath::TURN / 4 * std::min(second / _risingSeconds, 1.0));
  return _loudness * moving * moving * SoundMath::fall(std::max(second - _risingSeconds, 0.0), ECHO_SECONDS);
}

double SeekBurst::seconds() const {
  return _travelSeconds + 5 * ECHO_SECONDS;
}
