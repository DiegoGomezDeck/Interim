#include "RunStep.hpp"


RunStep::RunStep(long long cycles) :
  _cycles(cycles)
{
}

long long RunStep::cycles() const {
  return _cycles;
}

void RunStep::performOn(OperatedRoom* room) const {
  room->runFor(_cycles);
}
