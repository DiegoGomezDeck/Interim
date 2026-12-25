#include "ScreenImages.hpp"


ScreenImages::ScreenImages(const FrameBuffer& frame) :
  _frame(frame)
{
}

bool ScreenImages::shows(const TextImage& image, bool ink) const {
  if (image.blackPixels() == 0) {
    return false;
  }
  for (int top = 0; top + image.height() <= FrameBuffer::HEIGHT; top++) {
    for (int left = 0; left + image.width() <= FrameBuffer::WIDTH; left++) {
      if (showsAt(image, left, top, ink)) {
        return true;
      }
    }
  }
  return false;
}

bool ScreenImages::showsAt(const TextImage& image, int left, int top, bool ink) const {
  for (int y = 0; y < image.height(); y++) {
    for (int x = 0; x < image.width(); x++) {
      if (_frame.isBlack(left + x, top + y) != (image.isBlack(x, y) == ink)) {
        return false;
      }
    }
  }
  return true;
}
