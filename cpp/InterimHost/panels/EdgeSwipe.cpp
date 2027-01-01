#include "EdgeSwipe.hpp"

#include "panels/PanelEdge.hpp"


static const Edge EDGES[] = { Edge::BOTTOM, Edge::LEFT, Edge::RIGHT };

EdgeSwipe::EdgeSwipe(const PagePoint& start, const PagePoint& move) :
  _start(start),
  _move(move)
{
}

PanelChange EdgeSwipe::changeOf(const EdgePanels& panels, const PageRect& page) const {
  if (panels.holdsAny()) {
    return PanelChange::none();
  }
  for (const Edge edge : EDGES) {
    if (showsPanelOf(edge, panels, page)) {
      return PanelChange::show(edge);
    }
    if (hidesPanelOf(edge, panels, page)) {
      return PanelChange::hide(edge);
    }
  }
  return PanelChange::none();
}

bool EdgeSwipe::showsPanelOf(Edge edge, const EdgePanels& panels, const PageRect& page) const {
  const bool startsAtTheEdge = PanelEdge::of(edge).distanceInside(page, _start) <= EDGE_ZONE;
  return panels.has(edge) && !panels.isOpen(edge) && startsAtTheEdge && goesIn(edge);
}

bool EdgeSwipe::hidesPanelOf(Edge edge, const EdgePanels& panels, const PageRect& page) const {
  return panels.isOpen(edge) && panels.frameIn(edge, page).contains(_start) && goesOut(panels.sideOf(edge));
}

bool EdgeSwipe::goesOut(Edge edge) const {
  return goesFarEnough(edge, PanelEdge::of(edge).outwardOf(_move));
}

bool EdgeSwipe::goesIn(Edge edge) const {
  return goesFarEnough(edge, -PanelEdge::of(edge).outwardOf(_move));
}

bool EdgeSwipe::goesFarEnough(Edge edge, double across) const {
  return across >= SHORTEST_SWIPE && across > PanelEdge::of(edge).alongOf(_move);
}
