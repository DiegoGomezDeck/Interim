#include "RoomClock.hpp"


RoomClock::RoomClock(MillisClock* host) :
  _host(host),
  _isPaused(false),
  _pausedAtMillis(0),
  _lostMillis(0)
{
}

void RoomClock::pause() {
  _pausedAtMillis = nowMillis();
  _isPaused       = true;
}

void RoomClock::resume() {
  _lostMillis = _host->nowMillis() - nowMillis();
  _isPaused   = false;
}

bool RoomClock::isPaused() const {
  return _isPaused;
}

double RoomClock::nowMillis() {
  return _isPaused ? _pausedAtMillis : _host->nowMillis() - _lostMillis;
}
