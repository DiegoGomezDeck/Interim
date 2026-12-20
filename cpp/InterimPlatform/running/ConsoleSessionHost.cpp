#include "ConsoleSessionHost.hpp"


ConsoleSessionHost::ConsoleSessionHost(std::ostream& out) :
  _start(std::chrono::steady_clock::now()),
  _out(out)
{
}

double ConsoleSessionHost::nowMillis() {
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - _start).count();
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
