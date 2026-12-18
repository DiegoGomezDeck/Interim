#include "Word16.hpp"

#include "words/Conversions.hpp"


unsigned short Word16::fromInt(int value) {
  return Conversions::toUnsignedShort(value);
}

unsigned short Word16::fromUnsignedInt(unsigned int value) {
  return fromInt(Conversions::toInt(value));
}

unsigned short Word16::add(unsigned short a, unsigned short b) {
  return addWithCarry(a, b, false);
}

bool Word16::carryOfAdd(unsigned short a, unsigned short b) {
  return carryOfAddWithCarry(a, b, false);
}

unsigned short Word16::addWithCarry(unsigned short a, unsigned short b, bool carryIn) {
  return fromInt(a + b + bitOf(carryIn));
}

bool Word16::carryOfAddWithCarry(unsigned short a, unsigned short b, bool carryIn) {
  return a + b + bitOf(carryIn) > MASK;
}

unsigned short Word16::complement(unsigned short word) {
  return fromInt(~word);
}

unsigned short Word16::shiftRight(unsigned short word, int count) {
  return fromInt(word >> count);
}

unsigned short Word16::shiftLeft(unsigned short word, int count) {
  return fromInt(word << count);
}

unsigned short Word16::cycleLeft(unsigned short word, int count) {
  return fromInt((word << count) | (word >> (BITS - count)));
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

int Word16::bitOf(bool flag) {
  return flag ? 1 : 0;
}
