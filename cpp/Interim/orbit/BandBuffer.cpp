#include "BandBuffer.hpp"

#include "words/Word16.hpp"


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

void BandBuffer::setBit(int x, int y, bool bit) {
  const int index = BandBuffer::index(x, y / WORD_BITS);
  const int mask  = LEFTMOST_BIT >> (y & BIT_IN_WORD);
  _words[index] = Word16::fromInt(bit ? _words[index] | mask : _words[index] & ~mask);
}

void BandBuffer::saveTo(SnapshotWriter* writer) const {
  for (int word = 0; word < WORDS; word++) {
    writer->writeWord(_words[word]);
  }
}

void BandBuffer::restoreFrom(SnapshotReader* reader) {
  for (int word = 0; word < WORDS; word++) {
    _words[word] = reader->readWord();
  }
}
