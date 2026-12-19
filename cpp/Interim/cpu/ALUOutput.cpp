#include "ALUOutput.hpp"


ALUOutput::ALUOutput(unsigned short word, bool carry) :
  _word(word),
  _carry(carry)
{
}

unsigned short ALUOutput::word() const {
  return _word;
}

bool ALUOutput::carry() const {
  return _carry;
}
