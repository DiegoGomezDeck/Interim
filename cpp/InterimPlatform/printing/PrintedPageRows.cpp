#include "PrintedPageRows.hpp"


std::vector<unsigned char> PrintedPageRows::of(const PrintedPage& page) {
  std::vector<unsigned char> rows;
  rows.reserve((size_t) (ROW_BYTES * HEIGHT));
  for (int row = 0; row < HEIGHT; row++) {
    for (int rowByte = 0; rowByte < ROW_BYTES; rowByte++) {
      rows.push_back((unsigned char) SheetPixels::byteAt(page, row, rowByte));
    }
  }
  return rows;
}
