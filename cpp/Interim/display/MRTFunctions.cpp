#include "MRTFunctions.hpp"

#include "microcode/Task.hpp"

#include <stdexcept>


MRTFunctions::MRTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::MRT)
{
}

bool MRTFunctions::definesF2(SpecialFunction2 f2) const {
  return false;
}

int MRTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  throw std::logic_error("MRT defines no task-specific F2");
}
