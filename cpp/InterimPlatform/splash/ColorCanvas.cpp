#include "ColorCanvas.hpp"

#include <algorithm>
#include <cmath>


static const unsigned char WHITE = 0xff;

ColorCanvas::ColorCanvas(int width, int top, int height) :
  _width(width),
  _top(top),
  _height(height),
  _rows((size_t) width * (size_t) height * CHANNELS, WHITE)
{
}

int ColorCanvas::firstColumnOf(const PageRect& rect) const {
  return std::max(0, (int) std::floor(rect.minX()));
}

int ColorCanvas::lastColumnOf(const PageRect& rect) const {
  return std::min(_width, (int) std::ceil(rect.maxX())) - 1;
}

int ColorCanvas::firstRowOf(const PageRect& rect) const {
  return std::max(_top, (int) std::floor(rect.minY()));
}

int ColorCanvas::lastRowOf(const PageRect& rect) const {
  return std::min(_top + _height, (int) std::ceil(rect.maxY())) - 1;
}

size_t ColorCanvas::indexOf(int x, int y) const {
  return ((size_t) (y - _top) * (size_t) _width + (size_t) x) * CHANNELS;
}

void ColorCanvas::blend(int x, int y, int color, double coverage) {
  const size_t pixel = indexOf(x, y);
  for (int channel = 0; channel < CHANNELS; channel++) {
    unsigned char* value = &_rows[pixel + (size_t) channel];
    const int      ink   = (color >> (8 * (CHANNELS - 1 - channel))) & 0xff;
    *value = (unsigned char) std::lround(*value + (ink - *value) * coverage);
  }
}

int ColorCanvas::colorAt(int x, int y) const {
  const size_t pixel = indexOf(x, y);
  return (_rows[pixel] << 16) | (_rows[pixel + 1] << 8) | _rows[pixel + 2];
}

const std::vector<unsigned char>& ColorCanvas::rows() const {
  return _rows;
}
