#include "Speed.hpp"

#include "SharedConversions.hpp"
#include "SharedMath.hpp"
#include "timing/AltoTiming.hpp"


static const double MILLIS_PER_SECOND      = 1000;
static const double REAL_CYCLES_PER_SECOND = SharedConversions::toDouble(AltoTiming::CYCLES_PER_SECOND);
static const double SHOWN_RATIO_STEPS      = 100;

Speed::Speed(long long cycles, double millis, int frames, double frameMillis) :
  _cycles(cycles),
  _millis(millis),
  _frames(frames),
  _frameMillis(frameMillis)
{
}

Speed::Speed(const Speed& other) :
  _cycles(other._cycles),
  _millis(other._millis),
  _frames(other._frames),
  _frameMillis(other._frameMillis)
{
}

void Speed::measure(long long cycles, double millis, int frames, double frameMillis) {
  _cycles      = cycles;
  _millis      = millis;
  _frames      = frames;
  _frameMillis = frameMillis;
}

long long Speed::cycles() const {
  return _cycles;
}

double Speed::millis() const {
  return _millis;
}

double Speed::cyclesPerSecond() const {
  return SharedConversions::toDouble(_cycles) * MILLIS_PER_SECOND / _millis;
}

double Speed::realTimeRatio() const {
  return cyclesPerSecond() / REAL_CYCLES_PER_SECOND;
}

bool Speed::isBelowRealTime() const {
  return SharedMath::round(realTimeRatio() * SHOWN_RATIO_STEPS) < SHOWN_RATIO_STEPS;
}

double Speed::millisPerFrame() const {
  return _frameMillis / _frames;
}
