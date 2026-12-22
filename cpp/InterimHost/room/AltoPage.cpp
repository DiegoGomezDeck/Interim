#include "AltoPage.hpp"

#include <algorithm>
#include <cmath>


AltoPage::AltoPage(const PageRect& rect, const PageSize& alto, double pixelsPerPoint) :
  _rect(rect),
  _alto(alto),
  _pixelsPerPoint(pixelsPerPoint)
{
}

const PageRect& AltoPage::rect() const {
  return _rect;
}

const PageSize& AltoPage::alto() const {
  return _alto;
}

AltoPage AltoPage::withRect(const PageRect& rect) const {
  return AltoPage(rect, _alto, _pixelsPerPoint);
}

double AltoPage::zoomFor(const ScreenScaling& scaling, double fitting) const {
  return scaling.pointsPerAltoPoint(std::max(0.0, fitting), _pixelsPerPoint);
}

PageSize AltoPage::screenAt(double zoom) const {
  return PageSize(_alto.width() * zoom, _alto.height() * zoom);
}

PageRect AltoPage::placed(double x, double y, double zoom) const {
  return PageRect(PagePoint(onWholePixel(x), onWholePixel(y)), screenAt(zoom));
}

PageRect AltoPage::centred(double zoom) const {
  const PageSize screen = screenAt(zoom);
  return placed(_rect.midX() - screen.width() / 2, _rect.midY() - screen.height() / 2, zoom);
}

double AltoPage::onWholePixel(double place) const {
  return std::round(place * _pixelsPerPoint) / _pixelsPerPoint;
}
