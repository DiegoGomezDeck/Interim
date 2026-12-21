#include "UnemulatedFunctions.hpp"

#include "cpu/Bus.hpp"


bool UnemulatedFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

int UnemulatedFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short UnemulatedFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

unsigned short UnemulatedFunctions::busAND(const MicroInstruction& instruction) {
  return Bus::UNDRIVEN;
}

void UnemulatedFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
}

int UnemulatedFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return NO_MODIFIER;
}

bool UnemulatedFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void UnemulatedFunctions::block() {
}

void UnemulatedFunctions::switchedTo() {
}

void UnemulatedFunctions::executing() {
}
