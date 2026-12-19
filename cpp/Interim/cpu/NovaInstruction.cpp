#include "NovaInstruction.hpp"

#include "words/Word16.hpp"


const Word16Field NovaInstruction::IR_6_TO_7  = Word16Field(8, 2);
const Word16Field NovaInstruction::IR_8       = Word16Field(7, 1);
const Word16Field NovaInstruction::IR_8_TO_15 = Word16Field(0, 8);

unsigned short NovaInstruction::disp(unsigned short ir) {
  const int displacement = IR_8_TO_15.extractFrom(ir);
  if (IR_6_TO_7.extractFrom(ir) == 0 || !IR_8.isSetIn(ir)) {
    return Word16::fromInt(displacement);
  }
  return Word16::fromInt(BUS_0_TO_7 | displacement);
}
