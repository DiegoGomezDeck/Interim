#include "WordFIFO.hpp"


WordFIFO::WordFIFO() :
  _first(0),
  _count(0)
{
  for (int i = 0; i < CAPACITY; i++) {
    _words[i] = 0;
  }
}

bool WordFIFO::isEmpty() const {
  return _count == 0;
}

bool WordFIFO::isFull() const {
  return _count == CAPACITY;
}

int WordFIFO::count() const {
  return _count;
}

unsigned short WordFIFO::first() const {
  return _words[_first];
}

int WordFIFO::cell(int place) const {
  return (_first + place) % CAPACITY;
}

void WordFIFO::load(unsigned short word) {
  if (isFull()) {
    take();
  }
  _words[cell(_count)] = word;
  _count++;
}

unsigned short WordFIFO::take() {
  const unsigned short word = first();
  _first = cell(1);
  _count = (_count + CAPACITY - 1) % CAPACITY;
  return word;
}

void WordFIFO::clear() {
  _first = 0;
  _count = 0;
}

void WordFIFO::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("count", _count);
  writer->openBlock("words");
  for (int place = 0; place < CAPACITY; place++) {
    writer->appendWord(_words[cell(place)]);
  }
  writer->closeBlock();
}

void WordFIFO::restoreFrom(SnapshotReader* reader) {
  _count = reader->readInt("count", _count);
  reader->openBlock("words", CAPACITY);
  for (int place = 0; place < CAPACITY; place++) {
    _words[cell(place)] = reader->nextWord(_words[cell(place)]);
  }
  reader->closeBlock();
}
