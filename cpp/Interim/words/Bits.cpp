#include "Bits.hpp"


unsigned int Bits::reversed(unsigned int value, int width) {
  unsigned int result = 0u;
  for (int bit = 0; bit < width; bit++) {
    result |= ((value >> bit) & 1u) << (width - 1 - bit);
  }
  return result;
}
