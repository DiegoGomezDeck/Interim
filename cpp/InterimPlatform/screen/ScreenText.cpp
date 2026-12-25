#include "ScreenText.hpp"


ScreenText::ScreenText(const FrameBuffer& frame, const ALFont& font) :
  _images(frame),
  _font(font)
{
}

bool ScreenText::shows(const std::string& text) const {
  return _images.shows(_font.imageOf(text), true);
}

bool ScreenText::showsInverse(const std::string& text) const {
  return _images.shows(_font.imageOf(text), false);
}

bool ScreenText::showsField(const std::string& label, const std::string& value) const {
  const TextImage labelImage = _font.imageOf(label);
  const TextImage valueImage = _font.imageOf(value);
  for (int top = 0; top + labelImage.height() <= FrameBuffer::HEIGHT; top++) {
    for (int left = 0; left + labelImage.width() <= FrameBuffer::WIDTH; left++) {
      if (_images.showsAt(labelImage, left, top, true) && showsOnLine(valueImage, left + labelImage.width(), top)) {
        return true;
      }
    }
  }
  return false;
}

bool ScreenText::showsOnLine(const TextImage& image, int left, int top) const {
  for (int x = left; x + image.width() <= FrameBuffer::WIDTH; x++) {
    if (_images.showsAt(image, x, top, true)) {
      return true;
    }
  }
  return false;
}
