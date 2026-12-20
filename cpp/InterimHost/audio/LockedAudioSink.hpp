#ifndef LockedAudioSink_hpp
#define LockedAudioSink_hpp

#include "audio/AudioSink.hpp"
#include "audio/ResamplingAudioSink.hpp"

#include <mutex>


class LockedAudioSink : public AudioSink {
private:
  ResamplingAudioSink* const _sink;
  std::mutex                 _mutex;

public:
  explicit LockedAudioSink(ResamplingAudioSink* sink);

  LockedAudioSink(const LockedAudioSink&) = delete;

  LockedAudioSink& operator=(const LockedAudioSink&) = delete;

  void writeSample(long long cycle, unsigned short sample) override;

  void render(float* levels, int frames);

};


#endif
