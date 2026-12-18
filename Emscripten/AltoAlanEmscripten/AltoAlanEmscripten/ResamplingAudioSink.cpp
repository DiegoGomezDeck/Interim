#include "ResamplingAudioSink.hpp"


float ResamplingAudioSink::level(unsigned short sample) {
  return ((float) sample - MID_SCALE) / MID_SCALE;
}

ResamplingAudioSink::ResamplingAudioSink(int framesPerSecond) :
  _queue(QUEUE_SAMPLES),
  _clock(framesPerSecond),
  _sample(SILENCE)
{
}

void ResamplingAudioSink::writeSample(long long cycle, unsigned short sample) {
  _queue.add({cycle, sample});
}

float ResamplingAudioSink::nextLevel() {
  holdSamplesUntil(_clock.cycle());
  _clock.advance();
  return level(_sample);
}

void ResamplingAudioSink::holdSamplesUntil(long long cycle) {
  while (!_queue.isEmpty() && _queue.first().cycle <= cycle) {
    _sample = _queue.remove().sample;
  }
}
