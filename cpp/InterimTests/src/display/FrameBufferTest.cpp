#include "doctest.h"

#include "display/FrameBuffer.hpp"
#include "snapshot/SnapshotCopy.hpp"


TEST_CASE("FrameBuffer is the Alto screen: 606 by 808 pixels, 38 words of 16 pixels per scanline (the last two pixels of each scanline fall off the right edge)") {
  CHECK((int) FrameBuffer::WIDTH == 606);
  CHECK((int) FrameBuffer::HEIGHT == 808);
  CHECK((int) FrameBuffer::SCANLINE_WORDS == 38);
}

TEST_CASE("FrameBuffer starts black, as an unlit CRT (ContrAlto 2 starts its display buffer unlit too)") {
  const FrameBuffer frame;
  CHECK(frame.isBlack(0, 0));
  CHECK(frame.isBlack(FrameBuffer::WIDTH - 1, FrameBuffer::HEIGHT - 1));
}

TEST_CASE("FrameBuffer draws a word of 16 pixels on a scanline, most significant bit leftmost, 1 black") {
  const int            scanline = 5;
  const int            word     = 2;
  const unsigned short leftmost = 0100000;
  const int            x        = word * 16;
  FrameBuffer          frame;
  frame.drawWord(scanline, word, leftmost);
  CHECK(frame.isBlack(x, scanline));
  CHECK(!frame.isBlack(x + 1, scanline));
  CHECK(!frame.isBlack(x + 15, scanline));
  CHECK(frame.isBlack(x + 16, scanline));
  CHECK(frame.isBlack(x, scanline + 1));
  CHECK(frame.word(scanline, word) == leftmost);
}

TEST_CASE("FrameBuffer draws a low resolution word over 32 pixels, each bit twice as wide") {
  const int            scanline = 7;
  const int            word     = 1;
  const unsigned short pattern  = 0140001;
  const int            x        = word * 32;
  FrameBuffer          frame;
  frame.drawLowResWord(scanline, word, pattern);
  CHECK(frame.word(scanline, 2 * word) == 0170000);
  CHECK(frame.word(scanline, 2 * word + 1) == 03);
  CHECK(frame.isBlack(x + 3, scanline));
  CHECK(!frame.isBlack(x + 4, scanline));
  CHECK(frame.isBlack(x + 31, scanline));
}

TEST_CASE("FrameBuffer ORs the 16 cursor bits in black from pixel x on, across a word boundary") {
  const int            scanline = 3;
  const int            x        = 20;
  const unsigned short cursor   = 0100001;
  const bool           inverse  = false;
  FrameBuffer          frame;
  frame.drawWord(scanline, 1, 0);
  frame.drawWord(scanline, 2, 0);
  frame.drawCursor(scanline, x, cursor, inverse);
  CHECK(frame.word(scanline, 1) == 04000);
  CHECK(frame.word(scanline, 2) == 010000);
}

TEST_CASE("FrameBuffer clears the cursor bits to white on an inverse (white on black) scanline") {
  const int            scanline = 3;
  const int            x        = 16;
  const unsigned short cursor   = 0177400;
  const bool           inverse  = true;
  FrameBuffer          frame;
  frame.drawCursor(scanline, x, cursor, inverse);
  CHECK(frame.word(scanline, 1) == 0377);
}

TEST_CASE("FrameBuffer clips the cursor at the right end of the scanline") {
  const int            scanline = 9;
  const int            x        = FrameBuffer::WIDTH - 1;
  const unsigned short cursor   = 0177777;
  const bool           inverse  = true;
  FrameBuffer          frame;
  frame.drawCursor(scanline, x, cursor, inverse);
  CHECK(!frame.isBlack(x, scanline));
  CHECK(frame.isBlack(0, scanline + 1));
}

TEST_CASE("FrameBuffer restored from a snapshot holds the words of every scanline it was saved with") {
  const int   lastScanline = FrameBuffer::HEIGHT - 1;
  const int   lastWord     = FrameBuffer::SCANLINE_WORDS - 1;
  FrameBuffer saved;
  FrameBuffer restored;
  saved.drawWord(0, 0, 0123456);
  saved.drawWord(lastScanline, lastWord, 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.word(0, 0) == 0123456);
  CHECK(restored.word(lastScanline, lastWord) == 0);
  CHECK(restored.word(1, 0) == saved.word(1, 0));
}
