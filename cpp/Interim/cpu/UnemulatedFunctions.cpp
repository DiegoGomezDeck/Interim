#include "UnemulatedFunctions.hpp"

#include "cpu/Bus.hpp"

#include <stdexcept>


bool UnemulatedFunctions::isEmulated(const MicroInstruction& instruction) const {
  return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && instruction.f1() != SpecialFunction1::BLOCK && !instruction.hasTaskSpecificF2();
}

int UnemulatedFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short UnemulatedFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("task-specific bus source not emulated yet");
}

unsigned short UnemulatedFunctions::f1BusSource(const MicroInstruction& instruction) const {
  return Bus::UNDRIVEN;
}

void UnemulatedFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  throw std::logic_error("task-specific F1 not emulated yet");
}

int UnemulatedFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  throw std::logic_error("task-specific F2 not emulated yet");
}

bool UnemulatedFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void UnemulatedFunctions::block() {
  throw std::logic_error("BLOCK not emulated yet");
}

void UnemulatedFunctions::switchedTo() {
}

void UnemulatedFunctions::executing() {
}
