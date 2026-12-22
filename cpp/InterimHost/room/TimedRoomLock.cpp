#include "TimedRoomLock.hpp"


static const double SEEN_WAIT_MILLIS = 100;

TimedRoomLock::TimedRoomLock(RoomLock* lock, MillisClock* clock, RoomLockObserver* observer) :
  _lock(lock),
  _clock(clock),
  _observer(observer)
{
}

void TimedRoomLock::lock() {
  const double startMillis = _clock->nowMillis();
  _lock->lock();
  const double waitedMillis = _clock->nowMillis() - startMillis;
  if (waitedMillis >= SEEN_WAIT_MILLIS) {
    _observer->hostWaited(waitedMillis);
  }
}

void TimedRoomLock::unlock() {
  _lock->unlock();
}
