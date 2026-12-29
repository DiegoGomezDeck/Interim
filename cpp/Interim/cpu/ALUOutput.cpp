#include "ALUOutput.hpp"


ALUOutput::ALUOutput() :
  _word(0),
  _carry(false)
{
}

void ALUOutput::hold(unsigned short word, bool carry) {
  _word  = word;
  _carry = carry;
}

unsigned short ALUOutput::word() const {
  return _word;
}

bool ALUOutput::carry() const {
  return _carry;
}
