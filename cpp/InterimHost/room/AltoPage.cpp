#include "AltoPage.hpp"

#include "SharedMath.hpp"

#include <algorithm>
#include <cmath>


static const double ROUNDING = 1e-6;

AltoPage::AltoPage(const PageRect& rect, const PageSize& alto, double pixelsPerPoint) :
  AltoPage(rect, alto, pixelsPerPoint, TitleBars::shown())
{
}

AltoPage::AltoPage(const PageRect& rect, const PageSize& alto, double pixelsPerPoint, const TitleBars& titleBars) :
  _rect(rect),
  _alto(alto),
  _pixelsPerPoint(pixelsPerPoint),
  _titleBars(titleBars)
{
}

const PageRect& AltoPage::rect() const {
  return _rect;
}

const PageSize& AltoPage::alto() const {
  return _alto;
}

const TitleBars& AltoPage::titleBars() const {
  return _titleBars;
}

AltoPage AltoPage::withTitleBars(const TitleBars& titleBars) const {
  return AltoPage(_rect, _alto, _pixelsPerPoint, titleBars);
}

AltoPage AltoPage::withAlto(const PageSize& alto) const {
  return AltoPage(_rect, alto, _pixelsPerPoint, _titleBars);
}

AltoPage AltoPage::withRect(const PageRect& rect) const {
  return AltoPage(rect, _alto, _pixelsPerPoint, _titleBars);
}

double AltoPage::zoomFor(const ScreenScaling& scaling, double fitting) const {
  return scaling.pointsPerAltoPoint(std::max(0.0, fitting), _pixelsPerPoint);
}

bool AltoPage::hasWholePixelsAt(double zoom) const {
  const double pixels = zoom * _pixelsPerPoint;
  return SharedMath::round(pixels) >= 1 && std::abs(pixels - SharedMath::round(pixels)) < ROUNDING;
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

PageRect AltoPage::centredWithTitle(double zoom, const TitlePlace& title) const {
  const PageSize screen = screenAt(zoom);
  return placed(_rect.midX() + (title.spaceBeside() - screen.width()) / 2, _rect.midY() + (title.spaceAbove() - screen.height()) / 2, zoom);
}

double AltoPage::onWholePixel(double place) const {
  return SharedMath::round(place * _pixelsPerPoint) / _pixelsPerPoint;
}
