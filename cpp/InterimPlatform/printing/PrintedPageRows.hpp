#ifndef PrintedPageRows_hpp
#define PrintedPageRows_hpp

#include "dover/PrintedPage.hpp"

#include <vector>


class PrintedPageRows {
private:
  static const int WORD_BITS = 16;
  static const int BYTE_BITS = 8;

  static bool ink(const PrintedPage& page, int scanLine, int bit);

public:
  static const int WIDTH     = PrintedPage::SCANLINES;
  static const int HEIGHT    = PrintedPage::SCANLINE_WORDS * WORD_BITS;
  static const int ROW_BYTES = (WIDTH + BYTE_BITS - 1) / BYTE_BITS;

  static std::vector<unsigned char> of(const PrintedPage& page);

};


#endif
