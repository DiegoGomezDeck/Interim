#include "AltoIIRunner.hpp"

#include <stdexcept>


AltoIIRunner::AltoIIRunner(AltoII* alto) :
  _alto(alto),
  _cycles(0),
  _halted(false),
  _haltReason()
{
}

void AltoIIRunner::runFrame() {
  if (_halted) {
    return;
  }
  try {
    cycleFrame();
  }
  catch (const std::logic_error& notEmulated) {
    _halted     = true;
    _haltReason = notEmulated.what();
  }
}

void AltoIIRunner::cycleFrame() {
  for (int cycle = 0; cycle < CYCLES_PER_FRAME; cycle++) {
    _alto->cycle();
    _cycles++;
  }
}

long long AltoIIRunner::cycles() const {
  return _cycles;
}

bool AltoIIRunner::isHalted() const {
  return _halted;
}

const std::string& AltoIIRunner::haltReason() const {
  return _haltReason;
}
