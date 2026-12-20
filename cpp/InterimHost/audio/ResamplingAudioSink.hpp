#ifndef ResamplingAudioSink_hpp
#define ResamplingAudioSink_hpp

#include "audio/AudioSampleQueue.hpp"
#include "audio/AudioSink.hpp"
#include "audio/PlaybackClock.hpp"
#include "timing/AltoTiming.hpp"


class ResamplingAudioSink : public AudioSink {
public:
  static constexpr int       QUEUE_SAMPLES        = 1 << 15;
  static constexpr long long LATENCY_NANOSECONDS  = AltoTiming::NANOSECONDS_PER_SECOND / 10;
  static constexpr long long LATENCY_CYCLES       = LATENCY_NANOSECONDS / AltoTiming::CYCLE_NANOSECONDS;
  static constexpr long long MAX_LEAD_NANOSECONDS = AltoTiming::NANOSECONDS_PER_SECOND / 4;
  static constexpr long long MAX_LEAD_CYCLES      = MAX_LEAD_NANOSECONDS / AltoTiming::CYCLE_NANOSECONDS;

private:
  static constexpr unsigned short SILENCE   = 0100000;
  static constexpr float          MID_SCALE = 32768.0f;

  AudioSampleQueue _queue;
  PlaybackClock    _clock;
  unsigned short   _sample;

  bool isLate(long long cycle) const;

  bool isTooFarAhead(long long cycle) const;

  void holdSamplesUntil(long long cycle);

public:
  static float level(unsigned short sample);

  explicit ResamplingAudioSink(int framesPerSecond);

  void writeSample(long long cycle, unsigned short sample) override;

  float nextLevel();

};


#endif
