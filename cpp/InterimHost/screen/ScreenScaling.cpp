#include "ScreenScaling.hpp"

#include "SharedMath.hpp"

#include <algorithm>
#include <cmath>


static const double WHOLE_PIXEL_TOLERANCE = 1e-9;

bool ScreenScaling::isSmooth(double fitting, double pixelsPerPoint) const {
  const double pixels = pointsPerAltoPoint(fitting, pixelsPerPoint) * pixelsPerPoint;
  return std::abs(pixels - SharedMath::round(pixels)) > WHOLE_PIXEL_TOLERANCE;
}

PageRect ScreenScaling::screenIn(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const {
  return screenInView(screenViewFrame(page, free, alto, pixelsPerPoint), alto, pixelsPerPoint);
}

PageRect ScreenScaling::screenInView(const PageRect& view, const PageSize& alto, double pixelsPerPoint) const {
  const double fitting = std::min(view.width() / alto.width(), view.height() / alto.height());
  const double points  = pointsPerAltoPoint(fitting, pixelsPerPoint);
  const double width   = alto.width() * points;
  const double height  = alto.height() * points;
  const double left    = centringMargin(view.width(), width, pixelsPerPoint);
  const double top     = centringMargin(view.height(), height, pixelsPerPoint);
  return PageRect(view.minX() + left, view.minY() + top, width, height);
}

double ScreenScaling::centringMargin(double room, double length, double pixelsPerPoint) {
  return std::floor((room - length) / 2 * pixelsPerPoint + WHOLE_PIXEL_TOLERANCE) / pixelsPerPoint;
}
