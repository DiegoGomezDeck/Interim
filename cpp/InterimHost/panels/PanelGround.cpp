#include "PanelGround.hpp"

#include <cmath>


PageRect PanelGround::of(const PageRect& page, const PageRect& safe, const PageRect& panel) {
  const double left   = outwards(panel.minX(), safe.minX(), page.minX());
  const double top    = outwards(panel.minY(), safe.minY(), page.minY());
  const double right  = outwards(panel.maxX(), safe.maxX(), page.maxX());
  const double bottom = outwards(panel.maxY(), safe.maxY(), page.maxY());
  return PageRect(left, top, right - left, bottom - top);
}

double PanelGround::outwards(double side, double safeSide, double pageSide) {
  return std::fabs(side - safeSide) < ROUNDING ? pageSide : side;
}
