#ifndef RoomSnapshots_hpp
#define RoomSnapshots_hpp

#include "Room.hpp"
#include "room/RoomLock.hpp"
#include "room/RoomRunner.hpp"
#include "running/RunSessions.hpp"
#include "snapshots/RoomSnapshot.hpp"


class RoomSnapshots {
private:
  const Room        _room;
  RoomLock* const   _lock;
  RoomRunner* const _runner;
  const RunSessions _runSessions;

public:
  RoomSnapshots(const Room& room, RoomLock* lock, RoomRunner* runner, const RunSessions& runSessions);

  RoomSnapshot take();

};


#endif
