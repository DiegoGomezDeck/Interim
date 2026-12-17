#include "Word16.hpp"


unsigned short Word16::fromInt(int value) {
  return (unsigned short) (value & MASK);
}

unsigned short Word16::fromUnsignedInt(unsigned int value) {
  return (unsigned short) (value & MASK);
}

unsigned short Word16::add(unsigned short a, unsigned short b) {
  return fromInt(a + b);
}

bool Word16::carryOfAdd(unsigned short a, unsigned short b) {
  return a + b > MASK;
}

unsigned short Word16::shiftRight(unsigned short word, int count) {
  return fromInt(word >> count);
}

unsigned short Word16::shiftLeft(unsigned short word, int count) {
  return fromInt(word << count);
}

bool Word16::isBelow(unsigned short a, unsigned short b) {
  return a < b;
}

int Word16::toSigned(unsigned short word) {
  return isNegative(word) ? word - MODULUS : word;
}

bool Word16::isNegative(unsigned short word) {
  return (word & SIGN_BIT) != 0;
}
