#include "LockedMachineFocus.hpp"

#include <mutex>


LockedMachineFocus::LockedMachineFocus(MachineFocus* focus, RoomLock* lock) :
  _focus(focus),
  _lock(lock)
{
}

void LockedMachineFocus::focus(int machine) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->focus(machine);
}

void LockedMachineFocus::overview() {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->overview();
}
