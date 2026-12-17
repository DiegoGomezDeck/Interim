#include "doctest.h"

#include "DisplayFrameScreen.hpp"
#include "display/DisplayFrame.hpp"


TEST_CASE("DisplayFrameScreen shows a DisplayFrame as an AltoScreen of 606 by 808 points, 38 words a scanline") {
  const int          points        = 606;
  const int          scanlines     = 808;
  const int          scanlineWords = 38;
  DisplayFrame       frame;
  DisplayFrameScreen screen(&frame);
  const AltoScreen&  altoScreen    = screen;
  CHECK(altoScreen.width() == points);
  CHECK(altoScreen.height() == scanlines);
  CHECK(altoScreen.scanlineWords() == scanlineWords);
}

TEST_CASE("DisplayFrameScreen reads the words the display controller drew, live, a 1 bit black: the complement of the DisplayFrame's, whose 1 bits are lit points") {
  const unsigned short lit     = 0123456;
  const unsigned short black   = 0054321;
  const unsigned short allDark = 0177777;
  DisplayFrame         frame;
  DisplayFrameScreen   screen(&frame);
  frame.drawWord(807, 37, lit);
  CHECK(screen.word(807, 37) == black);
  CHECK(screen.word(0, 0) == allDark);
}
