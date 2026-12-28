#ifndef RunningRoom_hpp
#define RunningRoom_hpp

#include "Room.hpp"
#include "RunCommand.hpp"
#include "audio/AudioSink.hpp"
#include "input/Pointer.hpp"
#include "room/LockedMachineFocus.hpp"
#include "room/LockedRoomPointer.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomInput.hpp"
#include "room/RoomLock.hpp"
#include "room/RoomRunner.hpp"
#include "room/RoomStage.hpp"
#include "running/RoomSessions.hpp"
#include "running/RunningMachine.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <vector>


class RunningRoom {
private:
  const Room                         _room;
  const std::vector<RunningMachine*> _machines;
  const RoomSessions                 _sessions;
  RoomClock* const                   _clock;
  RoomLock* const                    _lock;
  RoomRunner* const                  _runner;
  RoomFocus                          _focus;
  LockedMachineFocus                 _lockedFocus;
  RoomStage                          _stage;
  LockedRoomPointer                  _pointer;
  RoomInput                          _input;

  static RoomSessions sessionsOf(const std::vector<RunningMachine*>& machines);

  void refuseAHaltedMachine() const;

public:
  RunningRoom(const Room& room, const std::vector<RunningMachine*>& machines, AudioSink* speaker, RoomClock* clock, RoomLock* lock, RoomRunner* runner);

  ~RunningRoom();

  RunningRoom(const RunningRoom&) = delete;

  RunningRoom& operator=(const RunningRoom&) = delete;

  void step();

  void switchOff();

  void pause();

  void resume();

  bool isPaused() const;

  void powerOff(int machine);

  void powerOn(int machine);

  RoomSnapshot snapshot();

  RoomStage* stage();

  int shownMachine() const;

  std::vector<RunCommand> offeredCommands() const;

  RoomInput* input();

  Pointer* pointer();

};


#endif
