#include "CountingAudioSink.hpp"


CountingAudioSink::CountingAudioSink(AudioSink* sink, AudioActivity* activity) :
  _sink(sink),
  _activity(activity)
{
}

void CountingAudioSink::writeSample(long long cycle, unsigned short sample) {
  _sink->writeSample(cycle, sample);
  _activity->countSample(sample);
}
