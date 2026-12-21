#include "DisplayTaskFunctions.hpp"

#include <stdexcept>


DisplayTaskFunctions::DisplayTaskFunctions(DisplayController* controller, Task task) :
  _task(task),
  _controller(controller)
{
}

bool DisplayTaskFunctions::isEmulated(const MicroInstruction& instruction) const {
  return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && (!instruction.hasTaskSpecificF2() || definesF2(instruction.f2()));
}

int DisplayTaskFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short DisplayTaskFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("the display tasks define no task-specific bus source");
}

unsigned short DisplayTaskFunctions::busAND(const MicroInstruction& instruction) {
  return ALL_ONES;
}

void DisplayTaskFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  throw std::logic_error("the display tasks define no task-specific F1");
}

int DisplayTaskFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return executeDefinedF2(instruction, bus);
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
