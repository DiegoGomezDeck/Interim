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

int HammingCode::badBit(int syndrome) {
  const int syntab[] = {38, 37, 36, NO_BAD_BIT, 35, NO_BAD_BIT, 18, NO_BAD_BIT, 34, 29, 14, NO_BAD_BIT, 7, NO_BAD_BIT, 22, NO_BAD_BIT,
                        33, 27, 12, NO_BAD_BIT, 5, NO_BAD_BIT, 20, NO_BAD_BIT, 2, 31, 16, NO_BAD_BIT, 9, NO_BAD_BIT, 24, NO_BAD_BIT,
                        32, 26, 11, NO_BAD_BIT, 4, NO_BAD_BIT, 19, NO_BAD_BIT, 1, 30, 15, NO_BAD_BIT, 8, NO_BAD_BIT, 23, NO_BAD_BIT,
                        0, 28, 13, NO_BAD_BIT, 6, NO_BAD_BIT, 21, NO_BAD_BIT, 3, NO_BAD_BIT, 17, NO_BAD_BIT, 10, NO_BAD_BIT, 25, NO_BAD_BIT};
  return syntab[syndrome];
}

unsigned int HammingCode::corrected(unsigned int doubleWord, unsigned short checkBits) {
  const unsigned int one = 1u;
  const int          bit = badBit(syndrome(doubleWord, checkBits));
  if (!parityError(doubleWord, checkBits) || bit == NO_BAD_BIT || bit >= DATA_BITS) {
    return doubleWord;
  }
  return doubleWord ^ one << (LAST_DATA_BIT - bit);
}
