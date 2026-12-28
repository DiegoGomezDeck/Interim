#ifndef Interim_iOS_hpp
#define Interim_iOS_hpp

#include "AudioOutput_iOS.hpp"
#include "DeviceConditions_iOS.hpp"
#include "FrameTimers_iOS.hpp"
#include "InterimMachine_iOS.hpp"
#include "Room.hpp"
#include "RoomLog_iOS.hpp"
#include "RoomThreads.hpp"
#include "RunCommand.hpp"
#include "input/Pointer.hpp"
#include "network/PeerCable.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/LockedMachineFocus.hpp"
#include "room/LockedRoomPointer.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomInput.hpp"
#include "room/RoomRunner.hpp"
#include "room/RoomStage.hpp"
#include "room/TimedRoomLock.hpp"
#include "running/RoomStart.hpp"
#include "screen/AltoScreen.hpp"
#include "session/MillisClock.hpp"
#include "snapshots/RoomSnapshot.hpp"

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
  RoomLog_iOS                                            _log;
  DeviceConditions_iOS                                   _deviceConditions;
  TimedRoomLock                                          _lock;
  const std::vector<std::unique_ptr<InterimMachine_iOS>> _machines;
  RoomFocus                                              _focus;
  LockedMachineFocus                                     _lockedFocus;
  RoomStage                                              _stage;
  InfoView* const                                        _panelInfoView;
  LockedRoomPointer                                      _pointer;
  RoomInput                                              _input;

  static std::unique_ptr<RoomRunner> runnerOf(const Room& room, RoomThreads threads, FrameTimers* timers);

  static std::vector<std::unique_ptr<InterimMachine_iOS>> machinesOf(const std::string& promFolder, const Room& room, const RoomStart& start, MillisClock* clock, RoomLock* lock, RoomLog_iOS* log);

  std::vector<FocusableMachine*> focusableMachines() const;

  std::vector<SteppedMachine*> steppedMachines() const;

  std::vector<CycledMachine*> cycledMachines() const;

  void refuseAHaltedMachine() const;

public:
  Interim_iOS(const std::string& promFolder, const Room& room, const RoomStart& start, RoomThreads threads, id<SoundEngine> soundEngine);

  ~Interim_iOS() override;

  Interim_iOS(const Interim_iOS&) = delete;

  Interim_iOS& operator=(const Interim_iOS&) = delete;

  void step();

  void switchOff();

  void pause();

  void resume();

  bool isPaused() const;

  void powerOff(int machine);

  void powerOn(int machine);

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
