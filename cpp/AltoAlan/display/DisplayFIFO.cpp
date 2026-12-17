#include "DisplayFIFO.hpp"


DisplayFIFO::DisplayFIFO() :
  _first(0),
  _count(0)
{
  for (int i = 0; i < CAPACITY; i++) {
    _words[i] = 0;
  }
}

bool DisplayFIFO::isEmpty() const {
  return _count == 0;
}

bool DisplayFIFO::isFull() const {
  return _count >= FULL_WORDS;
}

void DisplayFIFO::load(unsigned short word) {
  if (_count == CAPACITY) {
    take();
  }
  _words[(_first + _count) % CAPACITY] = word;
  _count++;
}

unsigned short DisplayFIFO::take() {
  const unsigned short word = _words[_first];
  _first = (_first + 1) % CAPACITY;
  _count--;
  return word;
}

void DisplayFIFO::clear() {
  _first = 0;
  _count = 0;
}
