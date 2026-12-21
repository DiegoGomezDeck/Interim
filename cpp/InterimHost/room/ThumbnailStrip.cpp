#include "ThumbnailStrip.hpp"

#include "room/BottomThumbnailStrip.hpp"
#include "room/NoThumbnailStrip.hpp"
#include "room/RightThumbnailStrip.hpp"

#include <cmath>


static const double               SHARE_OF_PAGE = 0.2;
static const NoThumbnailStrip     NO_STRIP;
static const BottomThumbnailStrip BOTTOM;
static const RightThumbnailStrip  RIGHT;

const ThumbnailStrip& ThumbnailStrip::of(const PageSize& page, int machines) {
  if (machines == 1) {
    return NO_STRIP;
  }
  if (page.width() > page.height()) {
    return RIGHT;
  }
  return BOTTOM;
}

double ThumbnailStrip::thicknessAlong(double length) {
  return std::floor(length * SHARE_OF_PAGE);
}
