#include "RoomLog.hpp"

#include "log/LogText.hpp"


RoomLog::RoomLog(const Room& room, MillisClock* clock, LogSink* sink) :
  _room(room),
  _sink(sink),
  _pacing(),
  _pace(clock)
{
}

const std::string& RoomLog::labelOf(int machine) const {
  return _room.machine(machine).label();
}

void RoomLog::ready(int machine, double millis) {
  _sink->write(LogText::ready(labelOf(machine), millis));
}

void RoomLog::ran(int machine, const Speed& speed) {
  const std::lock_guard<std::mutex> pacing(_pacing);
  if (_pace.ran(machine, speed)) {
    _sink->write(_pace.isSlow() ? LogText::slow(_pace.slowest()) : LogText::backToRealTime(_pace.slowMillis()));
  }
}

void RoomLog::halted(int machine, const std::string& reason, long long cycles) {
  const std::lock_guard<std::mutex> pacing(_pacing);
  _pace.stopped(machine);
  _sink->write(LogText::halted(labelOf(machine), reason, cycles));
}

void RoomLog::powered(int machine, bool on) {
  const std::lock_guard<std::mutex> pacing(_pacing);
  if (on) {
    _pace.started(machine);
  }
  else {
    _pace.stopped(machine);
  }
}

void RoomLog::hostWaited(double millis) {
  _sink->write(LogText::hostWaited(millis));
}
