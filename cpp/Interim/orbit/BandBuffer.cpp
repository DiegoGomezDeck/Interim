#include "BandBuffer.hpp"


BandBuffer::BandBuffer() {
  for (int word = 0; word < WORDS; word++) {
    _words[word] = 0;
  }
}

int BandBuffer::index(int x, int word) {
  return x * SCANLINE_WORDS + word;
}

unsigned short BandBuffer::readAndClear(int x, int word) {
  const unsigned short read = _words[index(x, word)];
  _words[index(x, word)] = 0;
  return read;
}
