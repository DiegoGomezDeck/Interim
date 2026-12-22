#include "ConsoleRun.hpp"

#include "session/SystemName.hpp"

#include <chrono>
#include <thread>


static const std::string ROM_FOLDER = "/contralto2/ROM";

ConsoleRun::ConsoleRun(const Run& run, const std::string& restricted, EthernetCable* cable, std::ostream& out) :
  _out(out),
  _proms(restricted + ROM_FOLDER, SystemName::named(run.systemName()).promFolder()),
  _host(out),
  _sheetLines(out),
  _runSession(run, &_proms, restricted, &_host)
{
  session()->plugIntoCable(cable);
  session()->machine()->connectPageSink(&_sheetLines);
}

InterimSession* ConsoleRun::session() {
  return _runSession.session();
}

void ConsoleRun::runFor(int seconds) {
  const double endMillis = _host.nowMillis() + seconds * MILLIS_IN_SECOND;
  while (!session()->isHalted() && _host.nowMillis() < endMillis) {
    session()->step();
    std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_MILLIS));
  }
  _out << "ran " << session()->cycles() << " cycles\n";
}
