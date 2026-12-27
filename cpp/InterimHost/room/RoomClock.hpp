#ifndef RoomClock_hpp
#define RoomClock_hpp

#include "session/MillisClock.hpp"


class RoomClock : public MillisClock {
private:
  MillisClock* const _host;
  bool               _isPaused;
  double             _pausedAtMillis;
  double             _lostMillis;

public:
  explicit RoomClock(MillisClock* host);

  RoomClock(const RoomClock&) = delete;

  RoomClock& operator=(const RoomClock&) = delete;

  void pause();

  void resume();

  bool isPaused() const;

  double nowMillis() override;

};


#endif
