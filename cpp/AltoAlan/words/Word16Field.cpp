#include "Word16Field.hpp"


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
