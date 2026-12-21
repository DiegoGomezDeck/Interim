#include "doctest.h"

#include "room/NoRoomLock.hpp"


TEST_CASE("NoRoomLock locks nothing, for a room whose Altos all run on the host's thread: locked twice it does not wait") {
  NoRoomLock lock;
  lock.lock();
  lock.lock();
  lock.unlock();
  lock.unlock();
}
