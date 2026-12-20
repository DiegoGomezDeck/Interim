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

unsigned short WordFIFO::word(int index) const {
  return _words[(_first + index) % CAPACITY];
}

void WordFIFO::load(unsigned short word) {
  if (isFull()) {
    take();
  }
  _words[(_first + _count) % CAPACITY] = word;
  _count++;
}

unsigned short WordFIFO::take() {
  const unsigned short word = first();
  _first = (_first + 1) % CAPACITY;
  _count = (_count + CAPACITY - 1) % CAPACITY;
  return word;
}

void WordFIFO::clear() {
  _first = 0;
  _count = 0;
}
