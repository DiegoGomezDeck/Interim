#include "DisplayFIFO.hpp"


DisplayFIFO::DisplayFIFO() :
  _words()
{
}

bool DisplayFIFO::isEmpty() const {
  return _words.isEmpty();
}

bool DisplayFIFO::isFull() const {
  return _words.count() >= FULL_WORDS;
}

void DisplayFIFO::load(unsigned short word) {
  _words.load(word);
}

unsigned short DisplayFIFO::take() {
  return _words.take();
}

void DisplayFIFO::clear() {
  _words.clear();
}

void DisplayFIFO::saveTo(SnapshotWriter* writer) const {
  writer->writeFIFO(_words);
}

void DisplayFIFO::restoreFrom(SnapshotReader* reader) {
  reader->readFIFO(&_words);
}
