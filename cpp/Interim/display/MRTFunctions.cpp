#include "MRTFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "microcode/Task.hpp"


MRTFunctions::MRTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::MRT)
{
}

bool MRTFunctions::definesF2(SpecialFunction2 f2) const {
  return false;
}

int MRTFunctions::executeDefinedF2(const MicroInstruction& instruction, unsigned short bus) {
  return AddressModifier::NONE;
}
