#include "PARTFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "cpu/Bus.hpp"
#include "microcode/Task.hpp"


PARTFunctions::PARTFunctions(PriorityEncoder* wakeups) :
  _wakeups(wakeups)
{
}

bool PARTFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

int PARTFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short PARTFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

unsigned short PARTFunctions::busAND(const MicroInstruction& instruction) {
  return Bus::UNDRIVEN;
}

int PARTFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return AddressModifier::NONE;
}

int PARTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return AddressModifier::NONE;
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
