#include "ScreenRGBA.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


ScreenRGBA::ScreenRGBA(const AltoScreen* screen) :
  _screen(screen),
  _eightPoints(),
  _bytes(SharedConversions::toIndex(screen->width() * screen->height() * EightPointsRGBA::RGBA_BYTES))
{
}

void ScreenRGBA::paint() {
  for (int y = 0; y < _screen->height(); y++) {
    for (int x = 0; x < _screen->width(); x += WORD_POINTS) {
      paintWord(x, y);
    }
  }
}

void ScreenRGBA::paintWord(int x, int y) {
  const int word = _screen->word(y, x / WORD_POINTS);
  paintEightPoints(x, y, word >> 8);
  paintEightPoints(x + EightPointsRGBA::POINTS, y, word & 0377);
}

void ScreenRGBA::paintEightPoints(int x, int y, int bits) {
  if (x >= _screen->width()) {
    return;
  }
  const int points = std::min(_screen->width() - x, EightPointsRGBA::POINTS);
  const int first  = (y * _screen->width() + x) * EightPointsRGBA::RGBA_BYTES;
  std::copy_n(_eightPoints.of(bits), points * EightPointsRGBA::RGBA_BYTES, _bytes.begin() + first);
}

const unsigned char* ScreenRGBA::bytes() const {
  return _bytes.data();
}

int ScreenRGBA::byteCount() const {
  return SharedConversions::toInt(_bytes.size());
}
