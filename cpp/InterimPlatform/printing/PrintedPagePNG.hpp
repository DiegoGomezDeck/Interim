#ifndef PrintedPagePNG_hpp
#define PrintedPagePNG_hpp

#include "dover/PrintedPage.hpp"

#include <vector>


class PrintedPagePNG {
private:
  static const int WORD_BITS                    = 16;
  static const int BYTE_BITS                    = 8;
  static const int TEN_THOUSANDTHS_OF_A_METRE   = 10000;
  static const int INCH_IN_TEN_THOUSANDTHS      = 254;
  static const int HALF_INCH_IN_TEN_THOUSANDTHS = 127;

  static bool ink(const PrintedPage& page, int scanLine, int bit);

  static std::vector<unsigned char> rowsOf(const PrintedPage& page);

  static int pixelsPerMetre(int bitsPerInch);

public:
  static const int WIDTH  = PrintedPage::SCANLINES;
  static const int HEIGHT = PrintedPage::SCANLINE_WORDS * WORD_BITS;

  static std::vector<unsigned char> encode(const PrintedPage& page);

};


#endif
