#include "ConsoleRun.hpp"

#include "session/SystemName.hpp"


static const std::string ROM_FOLDER = "/contralto2/ROM";

ConsoleRun::ConsoleRun(const Run& run, const std::string& restricted, EthernetCable* cable, RunClock* clock, std::ostream& out) :
  _clock(clock),
  _out(out),
  _proms(restricted + ROM_FOLDER, SystemName::named(run.systemName()).promFolder()),
  _host(clock, out),
  _sheetLines(out),
  _runSession(run, &_proms, restricted, &_host)
{
  if (session()->isOff()) {
    session()->powerOn();
  }
  session()->plugIntoCable(cable);
  session()->machine()->connectPageSink(&_sheetLines);
}

InterimSession* ConsoleRun::session() {
  return _runSession.session();
}

void ConsoleRun::runFor(int seconds) {
  const double endMillis = _clock->nowMillis() + seconds * MILLIS_IN_SECOND;
  session()->step();
  while (!session()->isHalted() && _clock->nowMillis() < endMillis) {
    _clock->waitMillis(FRAME_MILLIS);
    session()->step();
  }
  _out << "ran " << session()->cycles() << " cycles\n";
}
