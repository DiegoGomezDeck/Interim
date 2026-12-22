#include "doctest.h"

#include "fakes/LateRoomLockFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/RoomLockObserverSpy.hpp"
#include "room/TimedRoomLock.hpp"

#include <vector>


TEST_CASE("TimedRoomLock locks and unlocks the room with the lock it decorates") {
  MillisClockFake     clock;
  LateRoomLockFake    room(&clock, 0);
  RoomLockObserverSpy observer;
  TimedRoomLock       lock(&room, &clock, &observer);
  lock.lock();
  CHECK(room.isLocked());
  lock.unlock();
  CHECK_FALSE(room.isLocked());
}

TEST_CASE("TimedRoomLock tells how long the host waited for the room when it is long enough to be seen") {
  MillisClockFake     clock;
  LateRoomLockFake    room(&clock, 100);
  RoomLockObserverSpy observer;
  TimedRoomLock       lock(&room, &clock, &observer);
  clock.setNowMillis(5000);
  lock.lock();
  CHECK(observer.waits() == std::vector<double>{ 100 });
}

TEST_CASE("TimedRoomLock says nothing of a shorter wait") {
  MillisClockFake     clock;
  LateRoomLockFake    room(&clock, 99);
  RoomLockObserverSpy observer;
  TimedRoomLock       lock(&room, &clock, &observer);
  lock.lock();
  CHECK(observer.waits().empty());
}
