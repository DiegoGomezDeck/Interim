#ifndef AudioOutput_iOS_hpp
#define AudioOutput_iOS_hpp

#include "LockedAudioSink.hpp"
#include "ResamplingAudioSink.hpp"

@class AVAudioEngine;


class AudioOutput_iOS {
private:
  AVAudioEngine* const _engine;
  const int            _framesPerSecond;
  ResamplingAudioSink  _resampling;
  LockedAudioSink      _sink;

  void play();

public:
  AudioOutput_iOS();

  AudioOutput_iOS(const AudioOutput_iOS&) = delete;

  AudioOutput_iOS& operator=(const AudioOutput_iOS&) = delete;

  ~AudioOutput_iOS();

  LockedAudioSink* sink();

  int framesPerSecond() const;

};


#endif
