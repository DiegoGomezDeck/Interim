#include "DisplayFrameScreen.hpp"

#include "words/Word16.hpp"


DisplayFrameScreen::DisplayFrameScreen(const DisplayFrame* frame) :
  _frame(frame)
{
}

int DisplayFrameScreen::width() const {
  return DisplayFrame::POINTS;
}

int DisplayFrameScreen::height() const {
  return DisplayFrame::SCANLINES;
}

int DisplayFrameScreen::scanlineWords() const {
  return DisplayFrame::WORDS;
}

unsigned short DisplayFrameScreen::word(int scanline, int word) const {
  return Word16::complement(_frame->word(scanline, word));
}
