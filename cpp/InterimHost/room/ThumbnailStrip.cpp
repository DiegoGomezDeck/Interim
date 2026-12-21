#include "ThumbnailStrip.hpp"

#include "room/BottomThumbnailStrip.hpp"
#include "room/NoThumbnailStrip.hpp"

#include <cmath>


static const double               SHARE_OF_PAGE = 0.2;
static const NoThumbnailStrip     NO_STRIP;
static const BottomThumbnailStrip BOTTOM;

const ThumbnailStrip& ThumbnailStrip::of(const PageSize&, int machines) {
  if (machines == 1) {
    return NO_STRIP;
  }
  return BOTTOM;
}

double ThumbnailStrip::thicknessAlong(double length) {
  return std::floor(length * SHARE_OF_PAGE);
}
