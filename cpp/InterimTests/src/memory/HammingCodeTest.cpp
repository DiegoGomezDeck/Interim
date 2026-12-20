#include "doctest.h"

#include "memory/HammingCode.hpp"


static const int          DOUBLE_WORD_COUNT              = 4;
static const unsigned int DOUBLE_WORDS[DOUBLE_WORD_COUNT] = {0x00000000u, 0xFFFFFFFFu, 0x12345678u, 0xA5A5C3C3u};
static const int          BITS                           = 39;
static const int          DATA_BITS                      = 32;
static const int          LAST_DATA_BIT                  = 31;
static const int          PARITY_BIT                     = 38;

static unsigned int flippedWord(unsigned int doubleWord, int bit) {
  return bit < DATA_BITS ? doubleWord ^ (1u << (LAST_DATA_BIT - bit)) : doubleWord;
}

static unsigned short flippedCheckBits(unsigned short checkBits, int bit) {
  return bit < DATA_BITS ? checkBits : (unsigned short) (checkBits ^ (1 << (PARITY_BIT - bit)));
}

TEST_CASE("HammingCode: a double word with its own check bits has syndrome 0 and no parity error (manual 5.5, Alto II; DIM 217174E sheet 14)") {
  const int noSyndrome = 0;
  for (int index = 0; index < DOUBLE_WORD_COUNT; index++) {
    const unsigned int   doubleWord = DOUBLE_WORDS[index];
    const unsigned short checkBits  = HammingCode::checkBits(doubleWord);
    CHECK(HammingCode::syndrome(doubleWord, checkBits) == noSyndrome);
    CHECK(!HammingCode::parityError(doubleWord, checkBits));
  }
}

TEST_CASE("HammingCode: flipping any one of the 39 bits of a double word gives the syndrome DMT's SYNTAB maps back to that bit, with a parity error (manual 5.5; DMT2Test.asm .SYNTAB)") {
  const int syntab[] = {38, 37, 36, -1, 35, -1, 18, -1, 34, 29, 14, -1,  7, -1, 22, -1,
                        33, 27, 12, -1,  5, -1, 20, -1,  2, 31, 16, -1,  9, -1, 24, -1,
                        32, 26, 11, -1,  4, -1, 19, -1,  1, 30, 15, -1,  8, -1, 23, -1,
                         0, 28, 13, -1,  6, -1, 21, -1,  3, -1, 17, -1, 10, -1, 25, -1};
  for (int index = 0; index < DOUBLE_WORD_COUNT; index++) {
    const unsigned int   doubleWord = DOUBLE_WORDS[index];
    const unsigned short checkBits  = HammingCode::checkBits(doubleWord);
    for (int bit = 0; bit < BITS; bit++) {
      const int syndrome = HammingCode::syndrome(flippedWord(doubleWord, bit), flippedCheckBits(checkBits, bit));
      CHECK(syntab[syndrome] == bit);
      CHECK(HammingCode::parityError(flippedWord(doubleWord, bit), flippedCheckBits(checkBits, bit)));
    }
  }
}

TEST_CASE("HammingCode names the bad bit of a syndrome as DMT's SYNTAB does: the one bit whose flip gives it, or none for a syndrome no single flip gives (DMT2Test.asm .SYNTAB)") {
  const int            syndromes  = 64;
  const unsigned int   doubleWord = 0x0F1E2D3Cu;
  const unsigned short checkBits  = HammingCode::checkBits(doubleWord);
  int                  flippedBit[syndromes];
  for (int syndrome = 0; syndrome < syndromes; syndrome++) {
    flippedBit[syndrome] = HammingCode::NO_BAD_BIT;
  }
  for (int bit = 0; bit < BITS; bit++) {
    flippedBit[HammingCode::syndrome(flippedWord(doubleWord, bit), flippedCheckBits(checkBits, bit))] = bit;
  }
  for (int syndrome = 0; syndrome < syndromes; syndrome++) {
    CHECK(HammingCode::badBit(syndrome) == flippedBit[syndrome]);
  }
}
