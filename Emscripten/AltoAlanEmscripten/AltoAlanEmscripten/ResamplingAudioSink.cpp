#include "ResamplingAudioSink.hpp"


float ResamplingAudioSink::level(unsigned short sample) {
  return ((float) sample - MID_SCALE) / MID_SCALE;
}

ResamplingAudioSink::ResamplingAudioSink(int framesPerSecond) :
  _framesPerSecond(framesPerSecond),
  _queue(QUEUE_SAMPLES),
  _sample(SILENCE),
  _phase(framesPerSecond)
{
}

void ResamplingAudioSink::writeSample(long long cycle, unsigned short sample) {
  _queue.add({cycle, sample});
}

float ResamplingAudioSink::nextLevel() {
  while (_phase >= _framesPerSecond) {
    _phase -= _framesPerSecond;
    holdNextSample();
  }
  _phase += SAMPLES_PER_SECOND;
  return level(_sample);
}

void ResamplingAudioSink::holdNextSample() {
  if (!_queue.isEmpty()) {
    _sample = _queue.remove().sample;
  }
}
