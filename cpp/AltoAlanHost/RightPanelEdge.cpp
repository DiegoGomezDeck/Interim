#include "RightPanelEdge.hpp"

#include <cmath>


PageRect RightPanelEdge::stripOf(const PageRect& rect, double thickness) const {
  return PageRect(rect.maxX() - thickness, rect.minY(), thickness, rect.height());
}

PageRect RightPanelEdge::stripBeyond(const PageRect& rect, double thickness) const {
  return PageRect(rect.maxX(), rect.minY(), thickness, rect.height());
}

PageRect RightPanelEdge::remainderOf(const PageRect& rect, double thickness) const {
  return PageRect(rect.minX(), rect.minY(), rect.width() - thickness, rect.height());
}

PageRect RightPanelEdge::gripOf(const PageRect& panel, double thickness) const {
  return PageRect(panel.minX(), panel.minY(), thickness, panel.height());
}

PageRect RightPanelEdge::contentOf(const PageRect& panel, double thickness) const {
  return PageRect(panel.minX() + thickness, panel.minY(), panel.width() - thickness, panel.height());
}

double RightPanelEdge::outwardOf(const PagePoint& move) const {
  return move.x();
}

double RightPanelEdge::alongOf(const PagePoint& move) const {
  return std::fabs(move.y());
}

double RightPanelEdge::distanceInside(const PageRect& page, const PagePoint& point) const {
  return page.maxX() - point.x();
}
