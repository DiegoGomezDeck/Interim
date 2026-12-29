#include "PrintedPage.hpp"


PrintedPage::PrintedPage() :
  _bitsPerInch(0)
{
  clear();
}

PrintedPage::PrintedPage(const PrintedPage& other) :
  _bitsPerInch(other._bitsPerInch)
{
  for (int index = 0; index < WORDS; index++) {
    _words[index] = other._words[index];
  }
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
  if (scanLine < SCANLINES) {
    _words[scanLine * SCANLINE_WORDS + word] = value;
  }
}

int PrintedPage::bitsPerInch() const {
  return _bitsPerInch;
}

void PrintedPage::setBitsPerInch(int bitsPerInch) {
  _bitsPerInch = bitsPerInch;
}

void PrintedPage::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("words");
  for (int index = 0; index < WORDS; index++) {
    writer->appendWord(_words[index]);
  }
  writer->closeBlock();
  writer->writeInt("bitsPerInch", _bitsPerInch);
}

void PrintedPage::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("words", WORDS);
  for (int index = 0; index < WORDS; index++) {
    _words[index] = reader->nextWord(_words[index]);
  }
  reader->closeBlock();
  _bitsPerInch = reader->readInt("bitsPerInch", _bitsPerInch);
}
