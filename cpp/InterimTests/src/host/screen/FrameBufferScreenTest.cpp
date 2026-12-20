#include "doctest.h"

#include "display/FrameBuffer.hpp"
#include "screen/FrameBufferScreen.hpp"


TEST_CASE("FrameBufferScreen shows a FrameBuffer as an AltoScreen of 606 by 808 points, 38 words a scanline") {
  const int         points        = 606;
  const int         scanlines     = 808;
  const int         scanlineWords = 38;
  FrameBuffer       frame;
  FrameBufferScreen screen(&frame);
  const AltoScreen& altoScreen    = screen;
  CHECK(altoScreen.width() == points);
  CHECK(altoScreen.height() == scanlines);
  CHECK(altoScreen.scanlineWords() == scanlineWords);
}

TEST_CASE("FrameBufferScreen reads the words the display controller drew, live, as they are: a 1 bit is black in both, and a new FrameBuffer is all black") {
  const unsigned short black    = 0123456;
  const unsigned short allBlack = 0177777;
  FrameBuffer          frame;
  FrameBufferScreen    screen(&frame);
  frame.drawWord(807, 37, black);
  CHECK(screen.word(807, 37) == black);
  CHECK(screen.word(0, 0) == allBlack);
}
