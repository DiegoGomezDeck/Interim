#ifndef ConsoleRun_hpp
#define ConsoleRun_hpp

#include "Run.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunClock.hpp"
#include "running/RunSession.hpp"
#include "running/SheetLines.hpp"
#include "session/EthernetCable.hpp"
#include "session/InterimSession.hpp"

#include <ostream>
#include <string>


class ConsoleRun {
private:
  static constexpr int FRAME_MILLIS     = 10;
  static constexpr int MILLIS_IN_SECOND = 1000;

  RunClock* const      _clock;
  std::ostream&        _out;
  const ROMFolderPROMs _proms;
  ConsoleSessionHost   _host;
  SheetLines           _sheetLines;
  RunSession           _runSession;

public:
  ConsoleRun(const Run& run, const std::string& resources, const std::string& restricted, EthernetCable* cable, RunClock* clock, std::ostream& out);

  ConsoleRun(const ConsoleRun&) = delete;

  ConsoleRun& operator=(const ConsoleRun&) = delete;

  InterimSession* session();

  void runFor(int seconds);

};


#endif
