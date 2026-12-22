#include "DisplayTaskFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "cpu/Bus.hpp"
#include "words/Word16.hpp"


DisplayTaskFunctions::DisplayTaskFunctions(DisplayController* controller, Task task) :
  _task(task),
  _controller(controller)
{
}

bool DisplayTaskFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

int DisplayTaskFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short DisplayTaskFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

unsigned short DisplayTaskFunctions::busAND(const MicroInstruction& instruction) {
  return Word16::ALL_ONES;
}

int DisplayTaskFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return AddressModifier::NONE;
}

int DisplayTaskFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return definesF2(instruction.f2()) ? executeDefinedF2(instruction, bus) : AddressModifier::NONE;
}

bool DisplayTaskFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void DisplayTaskFunctions::block() {
  removeWakeup();
}

void DisplayTaskFunctions::switchedTo() {
}

void DisplayTaskFunctions::executing() {
}

void DisplayTaskFunctions::removeWakeup() {
  _controller->removeWakeup(_task);
}

int DisplayTaskFunctions::condition(bool flag) const {
  return flag ? ONE : AddressModifier::NONE;
}
