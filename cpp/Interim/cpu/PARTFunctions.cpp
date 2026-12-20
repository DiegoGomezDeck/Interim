#include "PARTFunctions.hpp"

#include "cpu/Bus.hpp"
#include "microcode/Task.hpp"

#include <stdexcept>


PARTFunctions::PARTFunctions(PriorityEncoder* wakeups) :
  _wakeups(wakeups)
{
}

bool PARTFunctions::isEmulated(const MicroInstruction& instruction) const {
  return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && !instruction.hasTaskSpecificF2();
}

int PARTFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short PARTFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("the parity task defines no task-specific bus source");
}

unsigned short PARTFunctions::busAND(const MicroInstruction& instruction) {
  return Bus::UNDRIVEN;
}

void PARTFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  throw std::logic_error("the parity task defines no task-specific F1");
}

int PARTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  throw std::logic_error("the parity task defines no task-specific F2");
}

bool PARTFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void PARTFunctions::block() {
}

void PARTFunctions::switchedTo() {
  _wakeups->removeWakeup(Task::PART);
}

void PARTFunctions::executing() {
  _wakeups->removeWakeup(Task::PART);
}
