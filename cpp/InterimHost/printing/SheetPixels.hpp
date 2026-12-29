#ifndef SheetPixels_hpp
#define SheetPixels_hpp

#include "dover/PrintedPage.hpp"


class SheetPixels {
private:
  static const int WORD_BITS = 16;
  static const int BYTE_BITS = 8;
  static const int ALL_WHITE = 0xFF;

  static bool isInk(const PrintedPage& sheet, int row, int column);

public:
  static const int WIDTH     = PrintedPage::SCANLINES;
  static const int HEIGHT    = PrintedPage::SCANLINE_WORDS * WORD_BITS;
  static const int ROW_BYTES = (WIDTH + BYTE_BITS - 1) / BYTE_BITS;

  static int byteAt(const PrintedPage& sheet, int row, int rowByte);

};


#endif
