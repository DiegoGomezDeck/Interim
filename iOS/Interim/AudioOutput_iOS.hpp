#ifndef AudioOutput_iOS_hpp
#define AudioOutput_iOS_hpp

#include "audio/LockedAudioSink.hpp"
#include "audio/ResamplingAudioSink.hpp"

#include <dispatch/dispatch.h>

@class AVAudioEngine;
@class NSNotificationCenter;


class AudioOutput_iOS {
private:
  const dispatch_queue_t      _playback;
  AVAudioEngine* const        _engine;
  NSNotificationCenter* const _notifications;
  id                          _configurationChanges;
  id                          _interruptions;
  const int                   _framesPerSecond;
  ResamplingAudioSink         _resampling;
  LockedAudioSink             _sink;

  void play();

  void start();

  void restartOnConfigurationChange();

  void restartAfterInterruptions();

public:
  AudioOutput_iOS();

  AudioOutput_iOS(AVAudioEngine* engine, NSNotificationCenter* notifications);

  AudioOutput_iOS(const AudioOutput_iOS&) = delete;

  AudioOutput_iOS& operator=(const AudioOutput_iOS&) = delete;

  ~AudioOutput_iOS();

  LockedAudioSink* sink();

  int framesPerSecond() const;

  bool isPlaying() const;

};


#endif
