#ifndef ResamplingAudioSink_hpp
#define ResamplingAudioSink_hpp

#include "AudioSampleQueue.hpp"
#include "audio/AudioSink.hpp"


class ResamplingAudioSink : public AudioSink {
public:
  static constexpr int SAMPLES_PER_SECOND = 13000;

private:
  static constexpr int            QUEUE_SAMPLES = SAMPLES_PER_SECOND / 2;
  static constexpr unsigned short SILENCE       = 0100000;
  static constexpr float          MID_SCALE     = 32768.0f;

  const int        _framesPerSecond;
  AudioSampleQueue _queue;
  unsigned short   _sample;
  int              _phase;

  void holdNextSample();

public:
  static float level(unsigned short sample);

  explicit ResamplingAudioSink(int framesPerSecond);

  void writeSample(long long cycle, unsigned short sample) override;

  float nextLevel();

};


#endif
