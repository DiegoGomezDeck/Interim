#include "TridentFunctions.hpp"

#include "cpu/RAMRelatedFunctions.hpp"

#include <stdexcept>


TridentFunctions::TridentFunctions(TridentController* controller) :
  _controller(controller)
{
}

bool TridentFunctions::isEmulated(const MicroInstruction& instruction) const {
  return (!instruction.hasTaskSpecificF1() || isEmulated(instruction.f1())) && (!instruction.hasTaskSpecificF2() || isEmulated(instruction.f2()));
}

bool TridentFunctions::isEmulated(SpecialFunction1 f1) const {
  return RAMRelatedFunctions::isRAMRelated(f1);
}

bool TridentFunctions::isEmulated(SpecialFunction2 f2) const {
  return f2 == STATUS || f2 == WAIT || f2 == WAIT_15;
}

int TridentFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short TridentFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("the RAM board's S registers are the Trident tasks' task-specific bus sources, as they are RAM-related tasks");
}

unsigned short TridentFunctions::busAND(const MicroInstruction& instruction) {
  return instruction.f2() == STATUS ? _controller->status() : ALL_ONES;
}

void TridentFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  throw std::logic_error("the Trident tasks define no task-specific F1");
}

int TridentFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  if (instruction.f2() == WAIT || instruction.f2() == WAIT_15) {
    _controller->blockOutput();
  }
  return NONE;
}

bool TridentFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void TridentFunctions::switchedTo() {
}

void TridentFunctions::executing() {
}
