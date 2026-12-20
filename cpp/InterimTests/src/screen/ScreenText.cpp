#include "ScreenText.hpp"


ScreenText::ScreenText(const FrameBuffer& frame, const ALFont& font) :
  _frame(frame),
  _font(font)
{
}

bool ScreenText::shows(const std::string& text) const {
  return showsImage(_font.imageOf(text), true);
}

bool ScreenText::showsInverse(const std::string& text) const {
  return showsImage(_font.imageOf(text), false);
}

bool ScreenText::showsField(const std::string& label, const std::string& value) const {
  const TextImage labelImage = _font.imageOf(label);
  const TextImage valueImage = _font.imageOf(value);
  for (int top = 0; top + labelImage.height() <= FrameBuffer::HEIGHT; top++) {
    for (int left = 0; left + labelImage.width() <= FrameBuffer::WIDTH; left++) {
      if (matchesAt(labelImage, left, top, true) && showsOnLine(valueImage, left + labelImage.width(), top)) {
        return true;
      }
    }
  }
  return false;
}

bool ScreenText::showsOnLine(const TextImage& image, int left, int top) const {
  for (int x = left; x + image.width() <= FrameBuffer::WIDTH; x++) {
    if (matchesAt(image, x, top, true)) {
      return true;
    }
  }
  return false;
}

bool ScreenText::showsImage(const TextImage& image, bool ink) const {
  if (image.blackPixels() == 0) {
    return false;
  }
  for (int top = 0; top + image.height() <= FrameBuffer::HEIGHT; top++) {
    for (int left = 0; left + image.width() <= FrameBuffer::WIDTH; left++) {
      if (matchesAt(image, left, top, ink)) {
        return true;
      }
    }
  }
  return false;
}

bool ScreenText::matchesAt(const TextImage& image, int left, int top, bool ink) const {
  for (int y = 0; y < image.height(); y++) {
    for (int x = 0; x < image.width(); x++) {
      if (_frame.isBlack(left + x, top + y) != (image.isBlack(x, y) == ink)) {
        return false;
      }
    }
  }
  return true;
}
