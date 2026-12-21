#ifndef PrintedSheet_hpp
#define PrintedSheet_hpp

#include "dover/PrintedPage.hpp"

#include <vector>


class PrintedSheet {
private:
  static const int WORD_BITS      = 16;
  static const int TOP_BIT        = 0100000;
  static const int SCAN_LINE_BITS = PrintedPage::SCANLINE_WORDS * WORD_BITS;

  std::vector<unsigned short> _words;

  bool inked(int scanLine, int bit) const;

  int inkedBits(int firstScanLine, int lastScanLine, int firstBit, int lastBit) const;

public:
  explicit PrintedSheet(const PrintedPage& page);

  bool inkIn(int firstScanLine, int lastScanLine, int firstBit, int lastBit) const;

  bool inkedAll(int firstScanLine, int lastScanLine, int firstBit, int lastBit) const;

};


#endif
