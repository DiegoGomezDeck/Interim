#include "PlannedMachine.hpp"


PlannedMachine::PlannedMachine(const std::string& run, const std::string& label) :
  _run(run),
  _label(label)
{
}

const std::string& PlannedMachine::run() const {
  return _run;
}

const std::string& PlannedMachine::label() const {
  return _label;
}
