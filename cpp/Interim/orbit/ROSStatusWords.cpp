#include "ROSStatusWords.hpp"


int ROSStatusWords::statusNibble(int address) const {
  const int shift = (LAST_NIBBLE - address % NIBBLES_PER_WORD) * NIBBLE_BITS;
  return (statusWord(address / NIBBLES_PER_WORD) >> shift) & NIBBLE;
}
