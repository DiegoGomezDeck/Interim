#include "doctest.h"

#include "memory/HammingCode.hpp"
#include "memory/HammingCodeTable.hpp"


static const unsigned int ONE            = 1u;
static const int          DATA_BITS      = 32;
static const int          BYTE_BITS      = 8;
static const unsigned int BYTE_VALUES    = 256u;
static const int          CHECK_BIT_SETS = 128;

static void checkSameCheckBits(const HammingCodeTable& table, unsigned int doubleWord) {
  CHECK(table.checkBits(doubleWord) == HammingCode::checkBits(doubleWord));
}

TEST_CASE("HammingCodeTable gives the check bits of the parity chips for a double word with no bit, one bit or two bits set (manual 5.5, Alto II; DIM 217174E sheet 14)") {
  const HammingCodeTable table;
  checkSameCheckBits(table, 0u);
  for (int bit = 0; bit < DATA_BITS; bit++) {
    for (int otherBit = 0; otherBit <= bit; otherBit++) {
      checkSameCheckBits(table, ONE << bit | ONE << otherBit);
    }
  }
}

TEST_CASE("HammingCodeTable gives the check bits of the parity chips for every value of each byte of a double word, among other bits set (manual 5.5, Alto II; DIM 217174E sheet 14)") {
  const unsigned int     otherBits = 0xA5C3965Au;
  const HammingCodeTable table;
  for (int shift = 0; shift < DATA_BITS; shift += BYTE_BITS) {
    for (unsigned int value = 0; value < BYTE_VALUES; value++) {
      checkSameCheckBits(table, otherBits ^ value << shift);
    }
  }
}

TEST_CASE("HammingCodeTable gives the syndrome, the parity error and the corrected double word of the parity chips for any stored check bits (manual 5.5, Alto II; DIM 217174E sheet 14)") {
  const int              doubleWordCount              = 4;
  const unsigned int     doubleWords[doubleWordCount] = {0x00000000u, 0xFFFFFFFFu, 0x12345678u, 0xA5A5C3C3u};
  const HammingCodeTable table;
  for (int index = 0; index < doubleWordCount; index++) {
    const unsigned int doubleWord = doubleWords[index];
    for (int set = 0; set < CHECK_BIT_SETS; set++) {
      const unsigned short checkBits = (unsigned short) set;
      CHECK(table.syndrome(doubleWord, checkBits) == HammingCode::syndrome(doubleWord, checkBits));
      CHECK(table.parityError(doubleWord, checkBits) == HammingCode::parityError(doubleWord, checkBits));
      CHECK(table.corrected(doubleWord, checkBits) == HammingCode::corrected(doubleWord, checkBits));
    }
  }
}
