#ifndef RoomLog_hpp
#define RoomLog_hpp

#include "Room.hpp"
#include "log/LogSink.hpp"
#include "log/RoomPace.hpp"
#include "room/RoomLockObserver.hpp"
#include "session/MillisClock.hpp"
#include "session/Speed.hpp"

#include <mutex>
#include <string>


class RoomLog : public RoomLockObserver {
private:
  const Room     _room;
  LogSink* const _sink;
  std::mutex     _pacing;
  RoomPace       _pace;

  const std::string& labelOf(int machine) const;

public:
  RoomLog(const Room& room, MillisClock* clock, LogSink* sink);

  RoomLog(const RoomLog&) = delete;

  RoomLog& operator=(const RoomLog&) = delete;

  void ready(int machine, double millis);

  void ran(int machine, const Speed& speed);

  void halted(int machine, const std::string& reason, long long cycles);

  void powered(int machine, bool on);

  void hostWaited(double millis) override;

};


#endif
