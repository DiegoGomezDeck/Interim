#include "LockedAudioSink.hpp"


LockedAudioSink::LockedAudioSink(ResamplingAudioSink* sink) :
  _sink(sink),
  _mutex()
{
}

void LockedAudioSink::writeSample(long long cycle, unsigned short sample) {
  const std::lock_guard<std::mutex> lock(_mutex);
  _sink->writeSample(cycle, sample);
}

void LockedAudioSink::render(float* levels, int frames) {
  const std::lock_guard<std::mutex> lock(_mutex);
  for (int frame = 0; frame < frames; frame++) {
    levels[frame] = _sink->nextLevel();
  }
}
