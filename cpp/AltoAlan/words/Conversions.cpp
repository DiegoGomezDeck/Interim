#include "Conversions.hpp"


unsigned int Conversions::toUnsignedInt(int value) {
  return (unsigned int) value;
}

int Conversions::toInt(unsigned int value) {
  return (int) value;
}

unsigned short Conversions::toUnsignedShort(int value) {
  return (unsigned short) (value & UNSIGNED_SHORT_MASK);
}
