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
  const double height          = alto.height() * points;
  const double middleX         = std::clamp(free.midX(), page.minX() + halfWidth, page.maxX() - halfWidth);
  const double centred         = std::max(free.minY(), free.midY() - height / 2);
  const double top             = std::clamp(centred, page.minY(), page.maxY() - height);
  const double wholePixelLeft  = std::round((middleX - page.width() / 2) * pixelsPerPoint) / pixelsPerPoint;
  const double wholePixelTop   = std::round(top * pixelsPerPoint) / pixelsPerPoint;
  const double margin          = centringMargin(page.height(), height, pixelsPerPoint);
  return PageRect(PagePoint(wholePixelLeft, wholePixelTop - margin), page.size());
}
