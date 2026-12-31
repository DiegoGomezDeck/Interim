#ifndef LockedSpeaker_hpp
#define LockedSpeaker_hpp

#include "audio/AudioSink.hpp"

#include <mutex>


class LockedSpeaker : public AudioSink {
private:
  AudioSink* const  _speaker;
  std::mutex* const _mutex;

public:
  LockedSpeaker(AudioSink* speaker, std::mutex* mutex);

  void writeSample(long long cycle, unsigned short sample) override;

};


#endif
