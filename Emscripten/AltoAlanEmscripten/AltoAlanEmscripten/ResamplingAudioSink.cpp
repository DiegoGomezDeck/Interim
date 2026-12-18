#include "ResamplingAudioSink.hpp"


float ResamplingAudioSink::level(unsigned short sample) {
  return ((float) sample - MID_SCALE) / MID_SCALE;
}

ResamplingAudioSink::ResamplingAudioSink(int framesPerSecond) :
  _queue(QUEUE_SAMPLES),
  _sample(SILENCE)
{
}

void ResamplingAudioSink::writeSample(unsigned short sample) {
  _queue.add(sample);
}

float ResamplingAudioSink::nextLevel() {
  if (!_queue.isEmpty()) {
    _sample = _queue.remove();
  }
  return level(_sample);
}
