#ifndef AudioOutput_iOS_hpp
#define AudioOutput_iOS_hpp

#include "LockedAudioSink.hpp"
#include "ResamplingAudioSink.hpp"

#include <dispatch/dispatch.h>

@class AVAudioEngine;


class AudioOutput_iOS {
private:
  AVAudioEngine* const    _engine;
  const dispatch_queue_t  _playback;
  id                      _restarts;
  const int               _framesPerSecond;
  ResamplingAudioSink     _resampling;
  LockedAudioSink         _sink;

  void play();

  void start();

  void restartOnConfigurationChange();

public:
  AudioOutput_iOS();

  AudioOutput_iOS(const AudioOutput_iOS&) = delete;

  AudioOutput_iOS& operator=(const AudioOutput_iOS&) = delete;

  ~AudioOutput_iOS();

  LockedAudioSink* sink();

  int framesPerSecond() const;

  bool isPlaying() const;

};


#endif
