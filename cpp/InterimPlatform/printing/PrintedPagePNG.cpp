#include "PrintedPagePNG.hpp"

#include "images/PNGEncoder.hpp"


std::vector<unsigned char> PrintedPagePNG::encode(const PrintedPage& page) {
  return PNGEncoder::encode(WIDTH, HEIGHT, pixelsPerMetre(page.bitsPerInch()), rowsOf(page));
}

int PrintedPagePNG::pixelsPerMetre(int bitsPerInch) {
  return (bitsPerInch * TEN_THOUSANDTHS_OF_A_METRE + HALF_INCH_IN_TEN_THOUSANDTHS) / INCH_IN_TEN_THOUSANDTHS;
}

std::vector<unsigned char> PrintedPagePNG::rowsOf(const PrintedPage& page) {
  const int                  rowBytes = (WIDTH + BYTE_BITS - 1) / BYTE_BITS;
  std::vector<unsigned char> rows((size_t) (rowBytes * HEIGHT), 0xFF);
  for (int row = 0; row < HEIGHT; row++) {
    const int bit = HEIGHT - 1 - row;
    for (int scanLine = 0; scanLine < WIDTH; scanLine++) {
      if (ink(page, scanLine, bit)) {
        rows[(size_t) (row * rowBytes + scanLine / BYTE_BITS)] &= (unsigned char) ~(0x80 >> (scanLine % BYTE_BITS));
      }
    }
  }
  return rows;
}

bool PrintedPagePNG::ink(const PrintedPage& page, int scanLine, int bit) {
  return (page.word(scanLine, bit / WORD_BITS) & (0100000 >> (bit % WORD_BITS))) != 0;
}
