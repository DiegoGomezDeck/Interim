#ifndef PageLog_Emscripten_hpp
#define PageLog_Emscripten_hpp

#include "BrowserClock_Emscripten.hpp"
#include "LogSink_Emscripten.hpp"
#include "Room.hpp"
#include "log/RoomLog.hpp"
#include "room/RoomClock.hpp"

#include <memory>
#include <string>


class PageLog_Emscripten {
private:
  LogSink_Emscripten       _sink;
  BrowserClock_Emscripten  _browser;
  RoomClock                _clock;
  double                   _startMillis;
  std::unique_ptr<RoomLog> _room;

  void enter(const Room& room);

public:
  PageLog_Emscripten();

  PageLog_Emscripten(const PageLog_Emscripten&) = delete;

  PageLog_Emscripten& operator=(const PageLog_Emscripten&) = delete;

  void version(const std::string& version);

  void startsFromScratch(const std::string& roomFile, const std::string& roomText);

  void startsFromSnapshot(const std::string& roomFile, const std::string& roomText, const std::string& snapshot);

  void startsAgain();

  void notStarted(const std::string& reason);

  void ready(int machine);

  void ran(int machine, double cycles, double millis);

  void halted(int machine, const std::string& reason, double cycles);

  void powered(int machine, bool on);

  void pause();

  void resume();

  void snapshotSaved(const std::string& snapshot);

  void snapshotNotSaved(const std::string& reason);

  void snapshotRefused(const std::string& snapshot, const std::string& reason);

};


#endif
