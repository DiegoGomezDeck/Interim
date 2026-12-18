#ifndef ResamplingAudioSink_hpp
#define ResamplingAudioSink_hpp

#include "AudioSampleQueue.hpp"
#include "PlaybackClock.hpp"
#include "audio/AudioSink.hpp"


class ResamplingAudioSink : public AudioSink {
public:
  static constexpr int QUEUE_SAMPLES = 6500;

private:
  static constexpr unsigned short SILENCE   = 0100000;
  static constexpr float          MID_SCALE = 32768.0f;

  AudioSampleQueue _queue;
  PlaybackClock    _clock;
  unsigned short   _sample;

  void holdSamplesUntil(long long cycle);

public:
  static float level(unsigned short sample);

  explicit ResamplingAudioSink(int framesPerSecond);

  void writeSample(long long cycle, unsigned short sample) override;

  float nextLevel();

};


#endif
