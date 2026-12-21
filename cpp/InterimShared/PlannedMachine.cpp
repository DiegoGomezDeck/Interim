#include "PlannedMachine.hpp"


PlannedMachine::PlannedMachine(const std::string& run, const std::string& label) :
  _run(run),
  _label(label),
  _hasHostAddress(false),
  _hostAddress(NO_HOST_ADDRESS)
{
}

PlannedMachine::PlannedMachine(const std::string& run, const std::string& label, int hostAddress) :
  _run(run),
  _label(label),
  _hasHostAddress(true),
  _hostAddress(hostAddress)
{
}

const std::string& PlannedMachine::run() const {
  return _run;
}

const std::string& PlannedMachine::label() const {
  return _label;
}

bool PlannedMachine::hasHostAddress() const {
  return _hasHostAddress;
}

int PlannedMachine::hostAddress() const {
  return _hostAddress;
}

Run PlannedMachine::runAsPlanned(const Run& run) const {
  return _hasHostAddress ? run.onHostAddress(_hostAddress) : Run(run);
}
