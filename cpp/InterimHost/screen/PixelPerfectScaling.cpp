#include "PixelPerfectScaling.hpp"

#include "SharedMath.hpp"

#include <algorithm>
#include <cmath>


double PixelPerfectScaling::pointsPerAltoPoint(double fitting, double pixelsPerPoint) const {
  const double wholePixels = std::floor(fitting * pixelsPerPoint);
  if (wholePixels < 1) {
    return fitting;
  }
  return wholePixels / pixelsPerPoint;
}

PageRect PixelPerfectScaling::screenViewFrame(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const {
  const double fitting         = std::min(page.width() / alto.width(), page.height() / alto.height());
  const double points          = pointsPerAltoPoint(fitting, pixelsPerPoint);
  const double halfWidth       = alto.width() * points / 2;
  const double height          = alto.height() * points;
  const double middleX         = std::clamp(free.midX(), page.minX() + halfWidth, page.maxX() - halfWidth);
  const double centred         = std::max(free.minY(), free.midY() - height / 2);
  const double top             = std::clamp(centred, page.minY(), page.maxY() - height);
  const double wholePixelLeft  = SharedMath::round((middleX - page.width() / 2) * pixelsPerPoint) / pixelsPerPoint;
  const double wholePixelTop   = SharedMath::round(top * pixelsPerPoint) / pixelsPerPoint;
  const double margin          = centringMargin(page.height(), height, pixelsPerPoint);
  return PageRect(PagePoint(wholePixelLeft, wholePixelTop - margin), page.size());
}
