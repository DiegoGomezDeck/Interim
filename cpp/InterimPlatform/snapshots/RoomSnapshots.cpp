#include "RoomSnapshots.hpp"

#include "room/RoomSessions.hpp"

#include <mutex>


RoomSnapshots::RoomSnapshots(const Room& room, RoomLock* lock, RoomRunner* runner, const RunSessions& runSessions) :
  _room(room),
  _lock(lock),
  _runner(runner),
  _runSessions(runSessions)
{
}

RoomSnapshot RoomSnapshots::take() {
  const std::lock_guard<RoomLock> locked(*_lock);
  RoomSessions(_runSessions.sessions()).requireNoneHalted(_room);
  _runner->awaitSilence();
  return _runSessions.snapshot();
}
