#include "TextImage.hpp"


TextImage::TextImage(int height) :
  _height(height),
  _columns()
{
}

int TextImage::width() const {
  return (int) _columns.size();
}

int TextImage::height() const {
  return _height;
}

bool TextImage::isBlack(int x, int y) const {
  return _columns[(size_t) x][(size_t) y];
}

int TextImage::blackPixels() const {
  int black = 0;
  for (const std::vector<bool>& column : _columns) {
    for (const bool pixel : column) {
      black += pixel ? 1 : 0;
    }
  }
  return black;
}

void TextImage::appendBlock(int width, int hd, const std::vector<unsigned short>& bitmap) {
  for (int x = 0; x < width; x++) {
    std::vector<bool> column((size_t) _height, false);
    for (size_t row = 0; row < bitmap.size(); row++) {
      column[(size_t) hd + row] = (bitmap[row] & (LEFTMOST_BIT >> x)) != 0;
    }
    _columns.push_back(column);
  }
}
