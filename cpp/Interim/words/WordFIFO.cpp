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

int WordFIFO::count() const {
  return _count;
}

void WordFIFO::load(unsigned short word) {
  if (_count == CAPACITY) {
    take();
  }
  _words[(_first + _count) % CAPACITY] = word;
  _count++;
}

unsigned short WordFIFO::take() {
  const unsigned short word = _words[_first];
  _first = (_first + 1) % CAPACITY;
  _count--;
  return word;
}

void WordFIFO::clear() {
  _first = 0;
  _count = 0;
}
