#include "LockedSpeaker.hpp"


LockedSpeaker::LockedSpeaker(AudioSink* speaker, std::mutex* mutex) :
  _speaker(speaker),
  _mutex(mutex)
{
}

void LockedSpeaker::writeSample(long long cycle, unsigned short sample) {
  const std::lock_guard<std::mutex> lock(*_mutex);
  _speaker->writeSample(cycle, sample);
}
