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

TEST_CASE("DisplayFrameScreen reads the words the display controller drew, live") {
  const unsigned short bits = 0123456;
  DisplayFrame         frame;
  DisplayFrameScreen   screen(&frame);
  frame.drawWord(807, 37, bits);
  CHECK(screen.word(807, 37) == bits);
  CHECK(screen.word(0, 0) == 0);
}
