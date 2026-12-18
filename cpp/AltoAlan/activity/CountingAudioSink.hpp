#ifndef CountingAudioSink_hpp
#define CountingAudioSink_hpp

#include "activity/AudioActivity.hpp"
#include "audio/AudioSink.hpp"


class CountingAudioSink : public AudioSink {
private:
  AudioSink* const     _sink;
  AudioActivity* const _activity;

public:
  CountingAudioSink(AudioSink* sink, AudioActivity* activity);

  void writeSample(long long cycle, unsigned short sample);

};


#endif
