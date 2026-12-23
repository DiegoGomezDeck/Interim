#include "DisplayTaskFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "cpu/Bus.hpp"


DisplayTaskFunctions::DisplayTaskFunctions(DisplayController* controller, Task task) :
  _task(task),
  _controller(controller)
{
}

bool DisplayTaskFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

void DisplayTaskFunctions::answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers) {
}

unsigned short DisplayTaskFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

int DisplayTaskFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return AddressModifier::NONE;
}

int DisplayTaskFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return definesF2(instruction.f2()) ? executeDefinedF2(instruction, bus) : AddressModifier::NONE;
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
