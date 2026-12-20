#include "DisplayTaskFunctions.hpp"

#include "cpu/Bus.hpp"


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
  return ALL_ONES;
}

int DisplayTaskFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return NO_MODIFIER;
}

int DisplayTaskFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return definesF2(instruction.f2()) ? executeDefinedF2(instruction, bus) : NO_MODIFIER;
}

bool DisplayTaskFunctions::definesF2(SpecialFunction2 f2) const {
  return false;
}

int DisplayTaskFunctions::executeDefinedF2(const MicroInstruction& instruction, unsigned short bus) {
  return NO_MODIFIER;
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
  return flag ? ONE : NO_MODIFIER;
}
