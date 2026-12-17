#include "FrameBufferScreen.hpp"


FrameBufferScreen::FrameBufferScreen(const FrameBuffer* frame) :
  _frame(frame)
{
}

int FrameBufferScreen::width() const {
  return FrameBuffer::WIDTH;
}

int FrameBufferScreen::height() const {
  return FrameBuffer::HEIGHT;
}

int FrameBufferScreen::scanlineWords() const {
  return FrameBuffer::SCANLINE_WORDS;
}

unsigned short FrameBufferScreen::word(int scanline, int word) const {
  return _frame->word(scanline, word);
}
