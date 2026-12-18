#include "PixelPerfectScaling.hpp"

#include <algorithm>
#include <cmath>


static const double ONE_PIXEL = 1;

double PixelPerfectScaling::pointsPerAltoPoint(double fitting, double pixelsPerPoint) const {
  return std::max(ONE_PIXEL, std::floor(fitting * pixelsPerPoint)) / pixelsPerPoint;
}

bool PixelPerfectScaling::isSmooth() const {
  return false;
}
