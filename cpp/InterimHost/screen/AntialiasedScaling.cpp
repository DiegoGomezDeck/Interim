#include "AntialiasedScaling.hpp"

#include <cmath>


static const double WHOLE_PIXELS_REACH = 1.1;

double AntialiasedScaling::pointsPerAltoPoint(double fitting, double pixelsPerPoint) const {
  const double pixels      = fitting * pixelsPerPoint;
  const double wholePixels = std::floor(pixels);
  if (wholePixels >= 1 && pixels < wholePixels * WHOLE_PIXELS_REACH) {
    return wholePixels / pixelsPerPoint;
  }
  return fitting;
}

PageRect AntialiasedScaling::screenViewFrame(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const {
  return free;
}
