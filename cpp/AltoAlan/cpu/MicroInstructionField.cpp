#include "MicroInstructionField.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"


MicroInstructionField::MicroInstructionField(int offset, int width) :
  _offset(offset),
  _mask((1 << width) - 1)
{
}

int MicroInstructionField::extractFrom(unsigned int microInstructionWord) const {
  return Word16::fromUnsignedInt(microInstructionWord >> _offset) & _mask;
}

bool MicroInstructionField::isSetIn(unsigned int microInstructionWord) const {
  return extractFrom(microInstructionWord) != 0;
}

unsigned int MicroInstructionField::wordOf(int value) const {
  return Conversions::toUnsignedInt(value) << _offset;
}
