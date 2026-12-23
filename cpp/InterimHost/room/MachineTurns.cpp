#include "MachineTurns.hpp"


MachineTurns::MachineTurns(const std::vector<SteppedMachine*>& machines) :
  _machines(machines)
{
}

void MachineTurns::step() {
  for (SteppedMachine* machine : _machines) {
    if (!machine->isHalted()) {
      machine->step();
    }
  }
}
