#include "LeftPanelEdge.hpp"

#include <cmath>


PageRect LeftPanelEdge::stripOf(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX(), rect.minY(), thickness, rect.height());
}

PageRect LeftPanelEdge::stripBeyond(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX() - thickness, rect.minY(), thickness, rect.height());
}

PageRect LeftPanelEdge::remainderOf(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX() + thickness, rect.minY(), rect.width() - thickness, rect.height());
}

PageRect LeftPanelEdge::gripOf(const PageRect& panel, double thickness) const {
  return PageRect(panel.maxX() - thickness, panel.minY(), thickness, panel.height());
}

PageRect LeftPanelEdge::contentOf(const PageRect& panel, double thickness) const {
  return PageRect(panel.minX(), panel.minY(), panel.width() - thickness, panel.height());
}

double LeftPanelEdge::outwardOf(const PagePoint& move) const {
  return -move.x();
}

double LeftPanelEdge::alongOf(const PagePoint& move) const {
  return std::fabs(move.y());
}

double LeftPanelEdge::distanceInside(const PageRect& page, const PagePoint& point) const {
  return point.x() - page.minX();
}
