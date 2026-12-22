#include "NoDeviceFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "cpu/Bus.hpp"


bool NoDeviceFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

int NoDeviceFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short NoDeviceFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return Bus::UNDRIVEN;
}

unsigned short NoDeviceFunctions::busAND(const MicroInstruction& instruction) {
  return Bus::UNDRIVEN;
}

int NoDeviceFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  return AddressModifier::NONE;
}

int NoDeviceFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return AddressModifier::NONE;
}

bool NoDeviceFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void NoDeviceFunctions::block() {
}

void NoDeviceFunctions::switchedTo() {
}

void NoDeviceFunctions::executing() {
}
