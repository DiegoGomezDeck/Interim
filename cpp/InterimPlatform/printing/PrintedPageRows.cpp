#include "PrintedPageRows.hpp"


std::vector<unsigned char> PrintedPageRows::of(const PrintedPage& page) {
  std::vector<unsigned char> rows((size_t) (ROW_BYTES * HEIGHT), 0xFF);
  for (int row = 0; row < HEIGHT; row++) {
    const int bit = HEIGHT - 1 - row;
    for (int scanLine = 0; scanLine < WIDTH; scanLine++) {
      if (ink(page, scanLine, bit)) {
        rows[(size_t) (row * ROW_BYTES + scanLine / BYTE_BITS)] &= (unsigned char) ~(0x80 >> (scanLine % BYTE_BITS));
      }
    }
  }
  return rows;
}

bool PrintedPageRows::ink(const PrintedPage& page, int scanLine, int bit) {
  return (page.word(scanLine, bit / WORD_BITS) & (0100000 >> (bit % WORD_BITS))) != 0;
}
