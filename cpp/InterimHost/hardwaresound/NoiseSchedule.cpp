#include "NoiseSchedule.hpp"

#include "audio/ResamplingAudioSink.hpp"
#include "timing/AltoTiming.hpp"


NoiseSchedule::NoiseSchedule(int framesPerSecond) :
  _framesPerSecond(framesPerSecond),
  _frame(0),
  _anchorFrame(0),
  _anchorCycle(0)
{
}

long long NoiseSchedule::frame() const {
  return _frame;
}

void NoiseSchedule::advance() {
  _frame++;
}

long long NoiseSchedule::framesIn(long long cycles) const {
  return cycles * _framesPerSecond / AltoTiming::CYCLES_PER_SECOND;
}

long long NoiseSchedule::expectedFrameOf(long long cycle) const {
  return _anchorFrame + framesIn(cycle - _anchorCycle);
}

bool NoiseSchedule::isTooFarAhead(long long cycle) const {
  return expectedFrameOf(cycle) > _frame + framesIn(ResamplingAudioSink::MAX_LEAD_CYCLES);
}

long long NoiseSchedule::frameOf(long long cycle) {
  const long long frame = expectedFrameOf(cycle);
  if (frame < _frame || isTooFarAhead(cycle)) {
    _anchorFrame = _frame + framesIn(ResamplingAudioSink::LATENCY_CYCLES);
    _anchorCycle = cycle;
    return _anchorFrame;
  }
  return frame;
}
