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

PageRect PixelPerfectScaling::screenViewFrame(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const {
  const double fitting         = std::min(page.width() / alto.width(), page.height() / alto.height());
  const double points          = pointsPerAltoPoint(fitting, pixelsPerPoint);
  const double halfWidth       = alto.width() * points / 2;
  const double halfHeight      = alto.height() * points / 2;
  const double middleX         = std::clamp(free.midX(), page.minX() + halfWidth, page.maxX() - halfWidth);
  const double middleY         = std::clamp(free.midY(), page.minY() + halfHeight, page.maxY() - halfHeight);
  const double wholePixelLeft  = std::round((middleX - page.width() / 2) * pixelsPerPoint) / pixelsPerPoint;
  const double wholePixelTop   = std::round((middleY - page.height() / 2) * pixelsPerPoint) / pixelsPerPoint;
  return PageRect(PagePoint(wholePixelLeft, wholePixelTop), page.size());
}
