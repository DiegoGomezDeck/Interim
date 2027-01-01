#ifndef Interim_iOS_hpp
#define Interim_iOS_hpp

#include "AudioOutput_iOS.hpp"
#include "DeviceConditions_iOS.hpp"
#include "FrameTimers_iOS.hpp"
#include "InterimMachine_iOS.hpp"
#include "Room.hpp"
#include "RoomOpening.hpp"
#include "RoomThreads.hpp"
#include "RunCommand.hpp"
#include "disk/DiskUnit.hpp"
#include "input/Pointer.hpp"
#include "log/LogSink.hpp"
#include "log/RoomLog.hpp"
#include "network/PeerCable.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomInput.hpp"
#include "room/RoomRunner.hpp"
#include "room/RoomStage.hpp"
#include "room/RunningMachine.hpp"
#include "room/RunningRoom.hpp"
#include "room/TimedRoomLock.hpp"
#include "running/RoomStart.hpp"
#include "running/RunSessions.hpp"
#include "screen/AltoScreen.hpp"
#include "session/MillisClock.hpp"
#include "snapshots/RoomSnapshot.hpp"
#include "snapshots/RoomSnapshots.hpp"

#include <memory>
#include <string>
#include <vector>

@class AltoScreenView;
@class InfoView;
@protocol SoundEngine;


class Interim_iOS : public MillisClock {
private:
  RoomClock                                              _clock;
  AudioOutput_iOS                                        _audioOutput;
  FrameTimers_iOS                                        _timers;
  const std::unique_ptr<RoomRunner>                      _runner;
  RoomLog                                                _log;
  DeviceConditions_iOS                                   _deviceConditions;
  TimedRoomLock                                          _lock;
  const std::vector<std::unique_ptr<InterimMachine_iOS>> _machines;
  InfoView* const                                        _panelInfoView;
  RunningRoom                                            _room;
  RoomSnapshots                                          _snapshots;

  static std::unique_ptr<RoomRunner> runnerOf(const Room& room, RoomThreads threads, FrameTimers* timers);

  static std::vector<std::unique_ptr<InterimMachine_iOS>> machinesOf(const InstalledPROMs& proms, const Room& room, const RoomStart& start, MillisClock* clock, RoomLock* lock, RoomLog* log, LogSink* sink, AudioOutput_iOS* audioOutput);

  std::vector<RunningMachine*> runningMachines() const;

  RoomClock* clockFor(RoomOpening opening);

  RunSessions runSessions() const;

public:
  Interim_iOS(const InstalledPROMs& proms, const Room& room, const RoomStart& start, RoomThreads threads, id<SoundEngine> soundEngine, LogSink* sink);

  Interim_iOS(const InstalledPROMs& proms, const Room& room, const RoomStart& start, RoomThreads threads, RoomOpening opening, id<SoundEngine> soundEngine, LogSink* sink);

  Interim_iOS(const Interim_iOS&) = delete;

  Interim_iOS& operator=(const Interim_iOS&) = delete;

  void begin();

  void showScreens() const;

  void step();

  void switchOff();

  void pause();

  void resume();

  bool isPaused() const;

  void powerOff(int machine);

  void powerOn(int machine);

  void startAgain(int machine);

  void changePack(int machine, DiskUnit unit, const std::string& path);

  std::vector<unsigned char> packImage(int machine, DiskUnit unit);

  void switchHardwareSoundTo(bool on);

  void switchFansAndMotorsTo(bool on);

  RoomSnapshot snapshot();

  int size() const;

  InterimMachine_iOS* machine(int index) const;

  RoomStage* stage();

  InterimMachine_iOS* shownMachine() const;

  std::vector<RunCommand> offeredCommands() const;

  AltoScreenView* screenView() const;

  InfoView* panelInfoView() const;

  RoomInput* input();

  Pointer* pointer();

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  double nowMillis() override;

};


#endif
