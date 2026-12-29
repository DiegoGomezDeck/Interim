#include "RoomPace.hpp"


static const double STEADY_MILLIS = 10000;

RoomPace::RoomPace(MillisClock* clock) :
  _clock(clock),
  _late(),
  _stopped(),
  _isSlow(false),
  _turningSinceMillis(),
  _slowSinceMillis(0),
  _slowMillis(0)
{
}

bool RoomPace::ran(int machine, const Speed& speed) {
  if (_stopped.count(machine) > 0) {
    return false;
  }
  measure(machine, speed);
  return turns();
}

void RoomPace::measure(int machine, const Speed& speed) {
  _late.erase(machine);
  if (speed.isBelowRealTime()) {
    _late.insert({ machine, speed });
  }
}

bool RoomPace::turns() {
  if (_late.empty() != _isSlow) {
    _turningSinceMillis.reset();
    return false;
  }
  const double nowMillis   = _clock->nowMillis();
  const double sinceMillis = _turningSinceMillis.value_or(nowMillis);
  _turningSinceMillis      = sinceMillis;
  if (nowMillis - sinceMillis < STEADY_MILLIS) {
    return false;
  }
  turn(sinceMillis);
  return true;
}

void RoomPace::turn(double sinceMillis) {
  if (_isSlow) {
    _slowMillis = sinceMillis - _slowSinceMillis;
  }
  else {
    _slowSinceMillis = sinceMillis;
  }
  _isSlow = !_isSlow;
  _turningSinceMillis.reset();
}

void RoomPace::stopped(int machine) {
  _late.erase(machine);
  _stopped[machine] = true;
}

void RoomPace::started(int machine) {
  _stopped.erase(machine);
}

bool RoomPace::isSlow() const {
  return _isSlow;
}

double RoomPace::slowMillis() const {
  return _slowMillis;
}

const Speed& RoomPace::slowest() const {
  int slowest = _late.begin()->first;
  for (const auto& [machine, speed] : _late) {
    if (speed.realTimeRatio() < _late.at(slowest).realTimeRatio()) {
      slowest = machine;
    }
  }
  return _late.at(slowest);
}
