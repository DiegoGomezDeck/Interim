#include "DVTFunctions.hpp"

#include "microcode/Task.hpp"


DVTFunctions::DVTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::DVT)
{
}

bool DVTFunctions::definesF2(SpecialFunction2 f2) const {
  return f2 == EVENFIELD;
}

int DVTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return condition(_controller->evenfield());
}

void DVTFunctions::switchedTo() {
  removeWakeup();
}
