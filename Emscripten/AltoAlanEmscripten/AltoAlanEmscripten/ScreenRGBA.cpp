#include "ScreenRGBA.hpp"


ScreenRGBA::ScreenRGBA(const AltoScreen* screen) :
  _screen(screen),
  _bytes((size_t) (screen->width() * screen->height() * RGBA_BYTES))
{
}

void ScreenRGBA::paint() {
  for (int y = 0; y < _screen->height(); y++) {
    for (int x = 0; x < _screen->width(); x++) {
      paintPoint(x, y, isBlack(x, y) ? BLACK : WHITE);
    }
  }
}

bool ScreenRGBA::isBlack(int x, int y) const {
  return (_screen->word(y, x / WORD_POINTS) & (LEFTMOST_BIT >> (x % WORD_POINTS))) != 0;
}

void ScreenRGBA::paintPoint(int x, int y, unsigned char shade) {
  const size_t first = (size_t) ((y * _screen->width() + x) * RGBA_BYTES);
  _bytes[first]     = shade;
  _bytes[first + 1] = shade;
  _bytes[first + 2] = shade;
  _bytes[first + 3] = OPAQUE;
}

const unsigned char* ScreenRGBA::bytes() const {
  return _bytes.data();
}

int ScreenRGBA::byteCount() const {
  return (int) _bytes.size();
}
