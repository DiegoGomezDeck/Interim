#ifndef AudioOutput_iOS_hpp
#define AudioOutput_iOS_hpp

#include "audio/LockedRoomSpeakers.hpp"
#include "audio/RoomSpeakers.hpp"
#include "hardwaresound/LockedHardwareSound.hpp"
#include "hardwaresound/RoomHardwareSound.hpp"

#include <dispatch/dispatch.h>

@class NSNotificationCenter;
@protocol SoundEngine;


class AudioOutput_iOS {
private:
  const dispatch_queue_t      _playback;
  const id<SoundEngine>       _engine;
  NSNotificationCenter* const _notifications;
  id                          _configurationChanges;
  id                          _interruptions;
  const int                   _framesPerSecond;
  RoomSpeakers                _roomSpeakers;
  LockedRoomSpeakers          _speakers;
  RoomHardwareSound           _roomHardwareSound;
  LockedHardwareSound         _hardwareSound;

  void play();

  void start();

  void restartOnConfigurationChange();

  void restartAfterInterruptions();

public:
  AudioOutput_iOS(int altos, id<SoundEngine> engine, NSNotificationCenter* notifications);

  AudioOutput_iOS(const AudioOutput_iOS&) = delete;

  AudioOutput_iOS& operator=(const AudioOutput_iOS&) = delete;

  ~AudioOutput_iOS();

  LockedRoomSpeakers* speakers();

  LockedHardwareSound* hardwareSound();

  int framesPerSecond() const;

  bool isPlaying() const;

};


#endif
