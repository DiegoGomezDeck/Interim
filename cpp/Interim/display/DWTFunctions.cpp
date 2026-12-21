#include "DWTFunctions.hpp"

#include "microcode/Task.hpp"


DWTFunctions::DWTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::DWT)
{
}

bool DWTFunctions::definesF2(SpecialFunction2 f2) const {
  return f2 == LOAD_DDR;
}

int DWTFunctions::executeDefinedF2(const MicroInstruction& instruction, unsigned short bus) {
  _controller->loadDDR(bus);
  return NO_MODIFIER;
}

void DWTFunctions::block() {
  _controller->blockDWT();
}
