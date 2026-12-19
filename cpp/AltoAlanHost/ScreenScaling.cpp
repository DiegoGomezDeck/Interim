#include "ScreenScaling.hpp"

#include <algorithm>
#include <cmath>


PageRect ScreenScaling::screenIn(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const {
  return screenInView(screenViewFrame(page, free, alto, pixelsPerPoint), alto, pixelsPerPoint);
}

PageRect ScreenScaling::screenInView(const PageRect& view, const PageSize& alto, double pixelsPerPoint) const {
  const double fitting = std::min(view.width() / alto.width(), view.height() / alto.height());
  const double points  = pointsPerAltoPoint(fitting, pixelsPerPoint);
  const double width   = alto.width() * points;
  const double height  = alto.height() * points;
  const double left    = std::floor((view.width() - width) / 2 * pixelsPerPoint) / pixelsPerPoint;
  const double top     = std::floor((view.height() - height) / 2 * pixelsPerPoint) / pixelsPerPoint;
  return PageRect(view.minX() + left, view.minY() + top, width, height);
}
