#include "CURTFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "microcode/Task.hpp"


CURTFunctions::CURTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::CURT)
{
}

bool CURTFunctions::definesF2(SpecialFunction2 f2) const {
  return f2 == LOAD_XPREG || f2 == LOAD_CSR;
}

int CURTFunctions::executeDefinedF2(const MicroInstruction& instruction, unsigned short bus) {
  if (instruction.f2() == LOAD_XPREG) {
    _controller->loadXPREG(bus);
  } else {
    _controller->loadCSR(bus);
  }
  return AddressModifier::NONE;
}

void CURTFunctions::block() {
  _controller->blockCURT();
}

void CURTFunctions::switchedTo() {
  _controller->runCURT();
}
