#include "Conversions.hpp"

#include "words/Word16.hpp"


unsigned int Conversions::toUnsignedInt(int value) {
  return (unsigned int) value;
}

int Conversions::toInt(unsigned int value) {
  return (int) value;
}

unsigned short Conversions::toUnsignedShort(int value) {
  return (unsigned short) (value & Word16::MASK);
}

unsigned short Conversions::lowWordOf(long long value) {
  return (unsigned short) (value & Word16::MASK);
}
