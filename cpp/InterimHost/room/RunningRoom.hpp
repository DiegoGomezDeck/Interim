#ifndef RunningRoom_hpp
#define RunningRoom_hpp

#include "Room.hpp"
#include "RunCommand.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskUnit.hpp"
#include "input/Pointer.hpp"
#include "room/LockedMachineFocus.hpp"
#include "room/LockedRoomPointer.hpp"
#include "room/MachineFocus.hpp"
#include "room/MachineFocuses.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomInput.hpp"
#include "room/RoomLock.hpp"
#include "room/RoomPacks.hpp"
#include "room/RoomRunner.hpp"
#include "room/RoomSessions.hpp"
#include "room/RoomStage.hpp"
#include "room/RunningMachine.hpp"

#include <string>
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
  MachineFocuses                     _focuses;
  RoomPacks                          _packs;
  RoomStage                          _stage;
  LockedRoomPointer                  _pointer;
  RoomInput                          _input;

  static RoomSessions sessionsOf(const std::vector<RunningMachine*>& machines);

  void start();

public:
  RunningRoom(const Room& room, const std::vector<RunningMachine*>& machines, RoomClock* clock, RoomLock* lock, RoomRunner* runner);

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

  void startAgain(int machine);

  void showPack(int machine, DiskUnit unit, const std::string& pack);

  void followFocus(MachineFocus* follower);

  RoomStage* stage();

  int shownMachine() const;

  std::vector<RunCommand> offeredCommands() const;

  RoomInput* input();

  Pointer* pointer();

};


#endif
