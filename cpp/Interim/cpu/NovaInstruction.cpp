#include "NovaInstruction.hpp"

#include "words/Word16.hpp"


const Word16Field NovaInstruction::IR_5_TO_7   = Word16Field(8, 3);
const Word16Field NovaInstruction::IR_6_TO_7   = Word16Field(8, 2);
const Word16Field NovaInstruction::IR_8        = Word16Field(7, 1);
const Word16Field NovaInstruction::IR_8_TO_15  = Word16Field(0, 8);
const Word16Field NovaInstruction::IR_10_TO_11 = Word16Field(4, 2);
const Word16Field NovaInstruction::IR_13_TO_15 = Word16Field(0, 3);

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

bool NovaInstruction::carryOfFunction(unsigned short ir, bool carry, bool aluc0) {
  switch (IR_5_TO_7.extractFrom(ir)) {
    case COM:
    case MOV:
    case AND:
      return carry;
    default:
      return carry != aluc0;
  }
}
