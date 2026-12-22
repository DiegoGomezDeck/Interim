#include "FrameBuffer.hpp"

#include "words/Word16.hpp"


FrameBuffer::FrameBuffer() {
  for (int i = 0; i < WORDS; i++) {
    _words[i] = BLACK;
  }
}

unsigned short FrameBuffer::word(int scanline, int word) const {
  return _words[index(scanline, word)];
}

bool FrameBuffer::isBlack(int x, int y) const {
  return (word(y, x / Word16::BITS) & Word16::shiftRight(LEFTMOST_BIT, x % Word16::BITS)) != 0;
}

void FrameBuffer::drawWord(int scanline, int word, unsigned short black) {
  _words[index(scanline, word)] = black;
}

void FrameBuffer::drawLowResWord(int scanline, int word, unsigned short black) {
  drawWord(scanline, 2 * word, stretch(black >> HALF_BITS));
  drawWord(scanline, 2 * word + 1, stretch(black & LOW_HALF));
}

void FrameBuffer::drawCursor(int scanline, int x, unsigned short cursor, bool inverse) {
  const int word  = x / Word16::BITS;
  const int shift = x % Word16::BITS;
  merge(scanline, word, Word16::shiftRight(cursor, shift), inverse);
  if (shift != 0 && word + 1 < SCANLINE_WORDS) {
    merge(scanline, word + 1, Word16::shiftLeft(cursor, Word16::BITS - shift), inverse);
  }
}

int FrameBuffer::index(int scanline, int word) {
  return scanline * SCANLINE_WORDS + word;
}

unsigned short FrameBuffer::stretch(int half) {
  int stretched = 0;
  for (int bit = 0; bit < HALF_BITS; bit++) {
    if (((half >> bit) & 1) != 0) {
      stretched |= BIT_PAIR << (2 * bit);
    }
  }
  return Word16::fromInt(stretched);
}

void FrameBuffer::merge(int scanline, int word, unsigned short bits, bool inverse) {
  const int i = index(scanline, word);
  _words[i] = Word16::fromInt(inverse ? _words[i] & ~bits : _words[i] | bits);
}

void FrameBuffer::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("words");
  for (int i = 0; i < WORDS; i++) {
    writer->appendWord(_words[i]);
  }
  writer->closeBlock();
}

void FrameBuffer::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("words", WORDS);
  for (int i = 0; i < WORDS; i++) {
    _words[i] = reader->nextWord(_words[i]);
  }
  reader->closeBlock();
}
