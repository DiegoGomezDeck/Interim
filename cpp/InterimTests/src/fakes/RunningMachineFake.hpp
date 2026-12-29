#ifndef RunningMachineFake_hpp
#define RunningMachineFake_hpp

#include "Run.hpp"
#include "cpu/PROMImages.hpp"
#include "fakes/RoomLockSpy.hpp"
#include "room/RunningMachine.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "session/MillisClock.hpp"

#include <sstream>
#include <string>
#include <vector>


class RunningMachineFake : public RunningMachine {
private:
  std::ostringstream       _out;
  ConsoleSessionHost       _host;
  RunSession               _runSession;
  const RoomLockSpy* const _lock;
  std::vector<std::string> _powersShown;

public:
  RunningMachineFake(const Run& run, const PROMImages* proms, MillisClock* clock, const RoomLockSpy* lock) :
    _out(),
    _host(clock, _out),
    _runSession(run, proms, "restricted", &_host),
    _lock(lock),
    _powersShown()
  {
  }

  RunSession* runSession() {
    return &_runSession;
  }

  InterimSession* session() override {
    return _runSession.session();
  }

  void showPower(bool on) override {
    const std::string power = on ? "on" : "off";
    _powersShown.push_back(power + (_lock->isLocked() ? " with the room locked" : ""));
  }

  const std::vector<std::string>& powersShown() const {
    return _powersShown;
  }

  long long cycles() const {
    return _runSession.session()->cycles();
  }

};


#endif
