#include "RightThumbnailStrip.hpp"

#include "panels/Edge.hpp"
#include "panels/PanelEdge.hpp"


PageRect RightThumbnailStrip::focusAreaOf(const PageRect& page, double gap) const {
  return PanelEdge::of(Edge::RIGHT).remainderOf(page, thicknessAlong(page.width()) + gap);
}

PageRect RightThumbnailStrip::stripOf(const PageRect& page) const {
  return PanelEdge::of(Edge::RIGHT).stripOf(page, thicknessAlong(page.width()));
}
