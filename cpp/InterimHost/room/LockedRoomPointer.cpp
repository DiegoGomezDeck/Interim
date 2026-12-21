#include "LockedRoomPointer.hpp"

#include <mutex>


LockedRoomPointer::LockedRoomPointer(RoomFocus* focus, RoomLock* lock) :
  _focus(focus),
  _lock(lock)
{
}

void LockedRoomPointer::moveTo(int x, int y) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->pointer()->moveTo(x, y);
}

void LockedRoomPointer::yieldMouse() {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->pointer()->yieldMouse();
}
