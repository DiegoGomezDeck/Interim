#include "NoDeviceFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "cpu/Bus.hpp"


bool NoDeviceFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

void NoDeviceFunctions::answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers) {
}

unsigned short NoDeviceFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

int NoDeviceFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return AddressModifier::NONE;
}

int NoDeviceFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return AddressModifier::NONE;
}

void NoDeviceFunctions::block() {
}

void NoDeviceFunctions::switchedTo() {
}

void NoDeviceFunctions::executing() {
}
