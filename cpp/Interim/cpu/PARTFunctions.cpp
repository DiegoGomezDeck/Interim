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

void PARTFunctions::answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers) {
}

unsigned short PARTFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

int PARTFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return AddressModifier::NONE;
}

int PARTFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return AddressModifier::NONE;
}

void PARTFunctions::block() {
}

void PARTFunctions::switchedTo() {
  _wakeups->removeWakeup(Task::PART);
}

void PARTFunctions::executing() {
  _wakeups->removeWakeup(Task::PART);
}
