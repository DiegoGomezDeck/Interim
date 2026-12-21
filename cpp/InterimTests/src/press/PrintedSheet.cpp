#include "PrintedSheet.hpp"


PrintedSheet::PrintedSheet(const PrintedPage& page) :
  _words()
{
  for (int scanLine = 0; scanLine < PrintedPage::SCANLINES; scanLine++) {
    for (int word = 0; word < PrintedPage::SCANLINE_WORDS; word++) {
      _words.push_back(page.word(scanLine, word));
    }
  }
}

bool PrintedSheet::inkIn(int firstScanLine, int lastScanLine, int firstBit, int lastBit) const {
  return inkedBits(firstScanLine, lastScanLine, firstBit, lastBit) > 0;
}

bool PrintedSheet::inkedAll(int firstScanLine, int lastScanLine, int firstBit, int lastBit) const {
  return inkedBits(firstScanLine, lastScanLine, firstBit, lastBit) == (lastScanLine - firstScanLine + 1) * (lastBit - firstBit + 1);
}

bool PrintedSheet::inked(int scanLine, int bit) const {
  const int wrapped = (bit % SCAN_LINE_BITS + SCAN_LINE_BITS) % SCAN_LINE_BITS;
  const int word    = scanLine * PrintedPage::SCANLINE_WORDS + wrapped / WORD_BITS;
  return (_words[(size_t) word] & (TOP_BIT >> (wrapped % WORD_BITS))) != 0;
}

int PrintedSheet::inkedBits(int firstScanLine, int lastScanLine, int firstBit, int lastBit) const {
  int count = 0;
  for (int scanLine = firstScanLine; scanLine <= lastScanLine; scanLine++) {
    for (int bit = firstBit; bit <= lastBit; bit++) {
      if (scanLine >= 0 && scanLine < PrintedPage::SCANLINES && inked(scanLine, bit)) {
        count++;
      }
    }
  }
  return count;
}
