#include "ConsoleSessionHost.hpp"


ConsoleSessionHost::ConsoleSessionHost(MillisClock* clock, std::ostream& out) :
  _clock(clock),
  _out(out)
{
}

double ConsoleSessionHost::nowMillis() {
  return _clock->nowMillis();
}

void ConsoleSessionHost::showFrame() {
}

void ConsoleSessionHost::showSpeed(const Speed&) {
}

void ConsoleSessionHost::showActivity(const AltoHardwareActivity&, bool) {
}

void ConsoleSessionHost::showHalt(const std::string& reason, long long cycles) {
  _out << "halted at cycle " << cycles << ": " << reason << "\n" << std::flush;
}

void ConsoleSessionHost::pagePrinted(const PrintTray&) {
}
