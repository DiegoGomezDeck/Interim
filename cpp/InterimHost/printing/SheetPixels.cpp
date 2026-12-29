#include "SheetPixels.hpp"


int SheetPixels::byteAt(const PrintedPage& sheet, int row, int rowByte) {
  int pixels = ALL_WHITE;
  for (int bit = 0; bit < BYTE_BITS; bit++) {
    if (isInk(sheet, row, rowByte * BYTE_BITS + bit)) {
      pixels &= ~(0x80 >> bit);
    }
  }
  return pixels;
}

bool SheetPixels::isInk(const PrintedPage& sheet, int row, int column) {
  const int bit = HEIGHT - 1 - row;
  return column < WIDTH && (sheet.word(column, bit / WORD_BITS) & (0100000 >> (bit % WORD_BITS))) != 0;
}
