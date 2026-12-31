#include "SeekBurst.hpp"

#include "hardwaresound/SoundMath.hpp"

#include <algorithm>
#include <cmath>


SeekBurst::SeekBurst(int tracks, long long firstFrame, int framesPerSecond) :
  NoiseBurst(firstFrame, framesPerSecond),
  _risingSeconds(travelSecondsOf(tracks) * 0.6),
  _travelSeconds(travelSecondsOf(tracks)),
  _loudness(1.1 * std::min(LOUDEST, std::sqrt(tracks / LOUDEST_MEASURED_TRACKS)))
{
}

double SeekBurst::travelSecondsOf(int tracks) {
  return 0.015 + 0.0086 * std::sqrt((double) tracks);
}

double SeekBurst::loudnessAt(double second) const {
  const double moving = std::sin(SoundMath::TURN / 4 * std::min(second / _risingSeconds, 1.0));
  return _loudness * moving * moving * SoundMath::fall(std::max(second - _risingSeconds, 0.0), ECHO_SECONDS);
}

double SeekBurst::seconds() const {
  return _travelSeconds + 5 * ECHO_SECONDS;
}
