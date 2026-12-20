#include "PrintedPage.hpp"


PrintedPage::PrintedPage() :
  _bitsPerInch(0)
{
  clear();
}

void PrintedPage::clear() {
  for (int index = 0; index < WORDS; index++) {
    _words[index] = 0;
  }
}

unsigned short PrintedPage::word(int scanLine, int word) const {
  return _words[scanLine * SCANLINE_WORDS + word];
}

void PrintedPage::setWord(int scanLine, int word, unsigned short value) {
  _words[scanLine * SCANLINE_WORDS + word] = value;
}

int PrintedPage::bitsPerInch() const {
  return _bitsPerInch;
}

void PrintedPage::setBitsPerInch(int bitsPerInch) {
  _bitsPerInch = bitsPerInch;
}
