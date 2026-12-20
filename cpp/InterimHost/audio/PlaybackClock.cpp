#include "PlaybackClock.hpp"

#include "timing/AltoTiming.hpp"


PlaybackClock::PlaybackClock(int framesPerSecond) :
  _cycleUnits(AltoTiming::CYCLE_NANOSECONDS * framesPerSecond),
  _cycle(0),
  _units(0)
{
}

long long PlaybackClock::cycle() const {
  return _cycle;
}

void PlaybackClock::advance() {
  _units += AltoTiming::NANOSECONDS_PER_SECOND;
  _cycle += _units / _cycleUnits;
  _units %= _cycleUnits;
}

void PlaybackClock::moveTo(long long cycle) {
  _cycle = cycle;
  _units = 0;
}
