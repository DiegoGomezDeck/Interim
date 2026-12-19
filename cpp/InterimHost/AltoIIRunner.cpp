#include "AltoIIRunner.hpp"


AltoIIRunner::AltoIIRunner(AltoII* alto) :
  _alto(alto),
  _cycles(0)
{
}

void AltoIIRunner::run(int cycles) {
  for (int cycle = 0; cycle < cycles && !isHalted(); cycle++) {
    _alto->cycle();
    if (!isHalted()) {
      _cycles++;
    }
  }
}

long long AltoIIRunner::cycles() const {
  return _cycles;
}

bool AltoIIRunner::isHalted() const {
  return _alto->isHalted();
}

const std::string& AltoIIRunner::haltReason() const {
  return _alto->haltReason();
}
