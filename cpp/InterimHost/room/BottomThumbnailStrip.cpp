#include "BottomThumbnailStrip.hpp"

#include "panels/Edge.hpp"
#include "panels/PanelEdge.hpp"


PageRect BottomThumbnailStrip::focusAreaOf(const PageRect& page, double gap) const {
  return PanelEdge::of(Edge::BOTTOM).remainderOf(page, thicknessAlong(page.height()) + gap);
}

PageRect BottomThumbnailStrip::stripOf(const PageRect& page) const {
  return PanelEdge::of(Edge::BOTTOM).stripOf(page, thicknessAlong(page.height()));
}
