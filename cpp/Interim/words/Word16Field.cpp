#include "Word16Field.hpp"

#include "words/Word16.hpp"


Word16Field::Word16Field(int offset, int width) :
  _offset(offset),
  _mask((1 << width) - 1)
{
}

int Word16Field::extractFrom(unsigned short word) const {
  return (word >> _offset) & _mask;
}

bool Word16Field::isSetIn(unsigned short word) const {
  return extractFrom(word) != 0;
}

unsigned short Word16Field::wordOf(int value) const {
  return Word16::fromInt(value << _offset);
}
