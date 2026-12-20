#include "HammingCode.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"


int HammingCode::oddParity(unsigned int value) {
  const unsigned int one    = 1u;
  unsigned int       folded = value;
  for (int shift = Word16::BITS; shift > 0; shift /= 2) {
    folded ^= folded >> shift;
  }
  return Conversions::toInt(folded & one);
}

int HammingCode::odd(unsigned int doubleWord, unsigned int chip) {
  return oddParity(doubleWord & chip);
}

int HammingCode::even(unsigned int doubleWord, unsigned int chip) {
  return odd(doubleWord, chip) ^ 1;
}

int HammingCode::hammingCode(unsigned int doubleWord) {
  const int hc0 = odd(doubleWord, A75) ^ even(doubleWord, A76);
  const int hc1 = even(doubleWord, A86) ^ even(doubleWord, A76);
  const int hc2 = odd(doubleWord, A64) ^ even(doubleWord, A85);
  const int hc3 = odd(doubleWord, A66) ^ even(doubleWord, A84);
  const int hc4 = odd(doubleWord, A63) ^ even(doubleWord, A84);
  const int hc5 = even(doubleWord, A87);
  return (hc0 << 5) | (hc1 << 4) | (hc2 << 3) | (hc3 << 2) | (hc4 << 1) | hc5;
}

int HammingCode::parityBit(unsigned int doubleWord) {
  return odd(doubleWord, A65) ^ even(doubleWord, A74);
}

unsigned short HammingCode::checkBits(unsigned int doubleWord) {
  return Word16::fromInt((hammingCode(doubleWord) << PARITY_BIT_SIZE) | parityBit(doubleWord));
}

int HammingCode::syndrome(unsigned int doubleWord, unsigned short checkBits) {
  return hammingCode(doubleWord) ^ (checkBits >> PARITY_BIT_SIZE);
}

bool HammingCode::parityError(unsigned int doubleWord, unsigned short checkBits) {
  return (oddParity(doubleWord) ^ oddParity(checkBits)) == 1;
}
