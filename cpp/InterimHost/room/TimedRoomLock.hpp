#ifndef TimedRoomLock_hpp
#define TimedRoomLock_hpp

#include "room/RoomLock.hpp"
#include "room/RoomLockObserver.hpp"
#include "session/MillisClock.hpp"


class TimedRoomLock : public RoomLock {
private:
  RoomLock* const         _lock;
  MillisClock* const      _clock;
  RoomLockObserver* const _observer;

public:
  TimedRoomLock(RoomLock* lock, MillisClock* clock, RoomLockObserver* observer);

  void lock() override;

  void unlock() override;

};


#endif
