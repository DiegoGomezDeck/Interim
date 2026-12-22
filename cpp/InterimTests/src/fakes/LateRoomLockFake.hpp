#ifndef LateRoomLockFake_hpp
#define LateRoomLockFake_hpp

#include "fakes/MillisClockFake.hpp"
#include "fakes/RoomLockSpy.hpp"


class LateRoomLockFake : public RoomLockSpy {
private:
  MillisClockFake* const _clock;
  const double           _millis;

public:
  LateRoomLockFake(MillisClockFake* clock, double millis) :
    _clock(clock),
    _millis(millis)
  {
  }

  void lock() override {
    _clock->setNowMillis(_clock->nowMillis() + _millis);
    RoomLockSpy::lock();
  }

};


#endif
