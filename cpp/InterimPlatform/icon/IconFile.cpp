#include "IconFile.hpp"

#include "images/PNGEncoder.hpp"
#include "splash/RoundedShape.hpp"

#include <cmath>


static const double CORNER_OF_AN_ICON = 0.2237;
static const int    OPAQUE            = 0xff;

IconFile::IconFile(const std::string& path, int pixels, bool isRounded) :
  _path(path),
  _pixels(pixels),
  _isRounded(isRounded)
{
}

const std::string& IconFile::path() const {
  return _path;
}

int IconFile::pixels() const {
  return _pixels;
}

bool IconFile::isRounded() const {
  return _isRounded;
}

std::vector<unsigned char> IconFile::withRoundCorners(const std::vector<unsigned char>& colors, int pixels) {
  const RoundedShape         page(PageRect(0, 0, pixels, pixels), CORNER_OF_AN_ICON * pixels);
  std::vector<unsigned char> translucent;
  for (int pixel = 0; pixel < pixels * pixels; pixel++) {
    const auto color = colors.begin() + 3L * pixel;
    translucent.insert(translucent.end(), color, color + 3);
    translucent.push_back((unsigned char) std::lround(OPAQUE * page.coverageOf(pixel % pixels, pixel / pixels)));
  }
  return translucent;
}

std::vector<unsigned char> IconFile::png(const IconDrawing& drawing) const {
  const ColorCanvas painted = drawing.painted(_pixels);
  return _isRounded ? PNGEncoder::encodeTranslucentColors(_pixels, _pixels, withRoundCorners(painted.rows(), _pixels)) : PNGEncoder::encodeColors(_pixels, _pixels, painted.rows());
}
