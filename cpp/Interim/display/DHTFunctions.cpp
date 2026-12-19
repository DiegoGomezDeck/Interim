#include "DHTFunctions.hpp"

#include "microcode/Task.hpp"
#include "words/Word16.hpp"


DHTFunctions::DHTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::DHT)
{
}

bool DHTFunctions::definesF2(SpecialFunction2 f2) const {
  return f2 == EVENFIELD || f2 == SETMODE;
}

int DHTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  if (instruction.f2() == EVENFIELD) {
    return condition(_controller->evenfield());
  }
  _controller->setmode(bus);
  return condition(Word16::isNegative(bus));
}

void DHTFunctions::block() {
  _controller->blockDHT();
}

void DHTFunctions::switchedTo() {
  removeWakeup();
}
