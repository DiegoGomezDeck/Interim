#include "TridentOutputFIFO.hpp"


TridentOutputFIFO::TridentOutputFIFO() :
  _words(),
  _tagBits()
{
}

bool TridentOutputFIFO::isEmpty() const {
  return _words.isEmpty();
}

int TridentOutputFIFO::count() const {
  return _words.count();
}

bool TridentOutputFIFO::isTag() const {
  return _tagBits.first() == TAG;
}

void TridentOutputFIFO::loadTag(unsigned short word) {
  load(word, TAG);
}

void TridentOutputFIFO::loadData(unsigned short word) {
  load(word, DATA);
}

void TridentOutputFIFO::load(unsigned short word, unsigned short tagBit) {
  if (_words.isFull()) {
    return;
  }
  _words.load(word);
  _tagBits.load(tagBit);
}

unsigned short TridentOutputFIFO::take() {
  _tagBits.take();
  return _words.take();
}

void TridentOutputFIFO::clear() {
  _words.clear();
  _tagBits.clear();
}

void TridentOutputFIFO::saveTo(SnapshotWriter* writer) const {
  writer->openSection("words");
  _words.saveTo(writer);
  writer->closeSection();
  writer->openSection("tagBits");
  _tagBits.saveTo(writer);
  writer->closeSection();
}

void TridentOutputFIFO::restoreFrom(SnapshotReader* reader) {
  reader->openSection("words");
  _words.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("tagBits");
  _tagBits.restoreFrom(reader);
  reader->closeSection();
}
