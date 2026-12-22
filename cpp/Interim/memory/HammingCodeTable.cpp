#include "HammingCodeTable.hpp"

#include "memory/HammingCode.hpp"
#include "words/Conversions.hpp"
#include "words/Word16.hpp"


HammingCodeTable::HammingCodeTable() :
  _checkBitsOfZero(HammingCode::checkBits(0u))
{
  for (int position = 0; position < BYTES; position++) {
    fill(position);
  }
}

void HammingCodeTable::fill(int position) {
  for (int value = 0; value < BYTE_VALUES; value++) {
    const unsigned int doubleWord = Conversions::toUnsignedInt(value) << (position * BYTE_BITS);
    _checkBitsFlipped[position * BYTE_VALUES + value] = Word16::fromInt(HammingCode::checkBits(doubleWord) ^ _checkBitsOfZero);
  }
}

int HammingCodeTable::checkBitsFlippedBy(unsigned int doubleWord, int position) const {
  const int value = Conversions::toInt(doubleWord >> (position * BYTE_BITS) & BYTE_MASK);
  return _checkBitsFlipped[position * BYTE_VALUES + value];
}

unsigned short HammingCodeTable::checkBits(unsigned int doubleWord) const {
  int bits = _checkBitsOfZero;
  for (int position = 0; position < BYTES; position++) {
    bits ^= checkBitsFlippedBy(doubleWord, position);
  }
  return Word16::fromInt(bits);
}

int HammingCodeTable::syndrome(unsigned int doubleWord, unsigned short storedCheckBits) const {
  return (checkBits(doubleWord) ^ storedCheckBits) >> PARITY_BIT_SIZE;
}

bool HammingCodeTable::parityError(unsigned int doubleWord, unsigned short storedCheckBits) const {
  return checkBits(doubleWord) != storedCheckBits && HammingCode::parityError(doubleWord, storedCheckBits);
}

unsigned int HammingCodeTable::corrected(unsigned int doubleWord, unsigned short storedCheckBits) const {
  return checkBits(doubleWord) == storedCheckBits ? doubleWord : HammingCode::corrected(doubleWord, storedCheckBits);
}
