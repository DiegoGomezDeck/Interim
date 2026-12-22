#include "NovaInstruction.hpp"

#include "words/Word16.hpp"


const Word16Field NovaInstruction::IR_0        = Word16Field(15, 1);
const Word16Field NovaInstruction::IR_1_TO_2   = Word16Field(13, 2);
const Word16Field NovaInstruction::IR_1_TO_7   = Word16Field( 8, 7);
const Word16Field NovaInstruction::IR_3_TO_4   = Word16Field(11, 2);
const Word16Field NovaInstruction::IR_6_TO_7   = Word16Field( 8, 2);
const Word16Field NovaInstruction::IR_8        = Word16Field( 7, 1);
const Word16Field NovaInstruction::IR_8_TO_9   = Word16Field( 6, 2);
const Word16Field NovaInstruction::IR_8_TO_15  = Word16Field( 0, 8);
const Word16Field NovaInstruction::IR_10_TO_11 = Word16Field( 4, 2);
const Word16Field NovaInstruction::IR_12       = Word16Field( 3, 1);
const Word16Field NovaInstruction::IR_13_TO_15 = Word16Field( 0, 3);

bool NovaInstruction::isArithmetic(unsigned short ir) {
  return IR_0.isSetIn(ir);
}

int NovaInstruction::acs(unsigned short ir) {
  return IR_1_TO_2.extractFrom(ir);
}

int NovaInstruction::acd(unsigned short ir) {
  return IR_3_TO_4.extractFrom(ir);
}

bool NovaInstruction::isNoLoad(unsigned short ir) {
  return IR_12.isSetIn(ir);
}

int NovaInstruction::shComplement(unsigned short ir) {
  return SH_COMPLEMENT - IR_8_TO_9.extractFrom(ir);
}

int NovaInstruction::dispatchAddress(unsigned short ir) {
  return IR_1_TO_7.extractFrom(ir);
}

unsigned short NovaInstruction::disp(unsigned short ir) {
  const int displacement = IR_8_TO_15.extractFrom(ir);
  if (IR_6_TO_7.extractFrom(ir) == 0 || !IR_8.isSetIn(ir)) {
    return Word16::fromInt(displacement);
  }
  return Word16::fromInt(BUS_0_TO_7 | displacement);
}

bool NovaInstruction::skips(unsigned short ir, unsigned short result, bool carry) {
  switch (IR_13_TO_15.extractFrom(ir)) {
    case SKP:
      return true;
    case SZC:
      return !carry;
    case SNC:
      return carry;
    case SZR:
      return result == 0;
    case SNR:
      return result != 0;
    case SEZ:
      return result == 0 || !carry;
    case SBN:
      return result != 0 && carry;
    default:
      return false;
  }
}

bool NovaInstruction::carryOfCY(unsigned short ir, bool carry) {
  switch (IR_10_TO_11.extractFrom(ir)) {
    case CY_Z:
      return false;
    case CY_O:
      return true;
    case CY_C:
      return !carry;
    default:
      return carry;
  }
}

bool NovaInstruction::carryOfFunction(bool carry, bool aluc0) {
  return carry != aluc0;
}
