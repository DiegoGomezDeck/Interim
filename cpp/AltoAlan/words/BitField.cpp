#include "BitField.hpp"

#include "words/Word16.hpp"


BitField::BitField(int offset, int width) :
  _offset(offset),
  _mask((1 << width) - 1)
{
}

int BitField::extractFrom(unsigned int word) const {
  return Word16::fromUnsignedInt(word >> _offset) & _mask;
}

bool BitField::isSetIn(unsigned int word) const {
  return extractFrom(word) != 0;
}
