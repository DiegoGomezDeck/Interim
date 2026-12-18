#include "CountingAudioSink.hpp"


CountingAudioSink::CountingAudioSink(AudioSink* sink, AudioActivity* activity) :
  _sink(sink),
  _activity(activity)
{
}

void CountingAudioSink::writeSample(unsigned short sample) {
  _sink->writeSample(sample);
  _activity->countSample();
}
