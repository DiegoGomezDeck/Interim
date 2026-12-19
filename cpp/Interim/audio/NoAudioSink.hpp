#ifndef NoAudioSink_hpp
#define NoAudioSink_hpp

#include "audio/AudioSink.hpp"


class NoAudioSink : public AudioSink {
public:
  void writeSample(long long cycle, unsigned short sample);

};


#endif
