#include "BottomPanelEdge.hpp"

#include <cmath>


PageRect BottomPanelEdge::stripOf(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX(), rect.maxY() - thickness, rect.width(), thickness);
}

PageRect BottomPanelEdge::stripBeyond(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX(), rect.maxY(), rect.width(), thickness);
}

PageRect BottomPanelEdge::remainderOf(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX(), rect.minY(), rect.width(), rect.height() - thickness);
}

PageRect BottomPanelEdge::gripOf(const PageRect& panel, double thickness) const {
  return PageRect(panel.minX(), panel.minY(), panel.width(), thickness);
}

PageRect BottomPanelEdge::contentOf(const PageRect& panel, double thickness) const {
  return PageRect(panel.minX(), panel.minY() + thickness, panel.width(), panel.height() - thickness);
}

double BottomPanelEdge::outwardOf(const PagePoint& move) const {
  return move.y();
}

double BottomPanelEdge::alongOf(const PagePoint& move) const {
  return std::fabs(move.x());
}

double BottomPanelEdge::distanceInside(const PageRect& page, const PagePoint& point) const {
  return page.maxY() - point.y();
}
