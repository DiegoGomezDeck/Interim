#include "RunStep.hpp"


RunStep::RunStep(long long cycles) :
  _cycles(cycles)
{
}

void RunStep::performOn(OperatedRoom* room) const {
  room->runFor(_cycles);
}
