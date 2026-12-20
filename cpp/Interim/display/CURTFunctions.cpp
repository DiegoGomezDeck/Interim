#include "CURTFunctions.hpp"

#include "microcode/Task.hpp"


CURTFunctions::CURTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::CURT)
{
}

bool CURTFunctions::definesF2(SpecialFunction2 f2) const {
  return f2 == LOAD_XPREG || f2 == LOAD_CSR;
}

int CURTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  if (instruction.f2() == LOAD_XPREG) {
    _controller->loadXPREG(bus);
  } else {
    _controller->loadCSR(bus);
  }
  return NO_MODIFIER;
}

void CURTFunctions::block() {
  _controller->blockCURT();
}

void CURTFunctions::switchedTo() {
  _controller->runCURT();
}
