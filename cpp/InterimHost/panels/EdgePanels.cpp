#include "EdgePanels.hpp"

#include "panels/PanelEdge.hpp"


void EdgePanels::add(Edge edge, double thickness) {
  _thickness[edge] = thickness;
}

void EdgePanels::addOverlay(Edge edge, double thickness) {
  add(edge, thickness);
  _overlays.insert(edge);
}

void EdgePanels::resize(Edge edge, double thickness) {
  if (has(edge)) {
    _thickness[edge] = thickness;
  }
}

bool EdgePanels::has(Edge edge) const {
  return _thickness.count(edge) > 0;
}

bool EdgePanels::isOverlay(Edge edge) const {
  return _overlays.count(edge) > 0 && !isPinned(edge);
}

bool EdgePanels::isOpen(Edge edge) const {
  return _open.count(edge) > 0 || isPinned(edge);
}

bool EdgePanels::isPinned(Edge edge) const {
  return _pinned.count(edge) > 0;
}

void EdgePanels::open(Edge edge) {
  if (has(edge)) {
    _open.insert(edge);
  }
}

void EdgePanels::close(Edge edge) {
  _open.erase(edge);
}

void EdgePanels::pin(Edge edge) {
  if (has(edge)) {
    _pinned.insert(edge);
  }
}

void EdgePanels::unpin(Edge edge) {
  _pinned.erase(edge);
}

PageRect EdgePanels::frameIn(Edge edge, const PageRect& page) const {
  const PanelEdge& panelEdge = PanelEdge::of(edge);
  const PageRect   room      = roomFor(edge, page);
  const double     thickness = _thickness.at(edge);
  return isOpen(edge) ? panelEdge.stripOf(room, thickness) : panelEdge.stripBeyond(room, thickness);
}

PageRect EdgePanels::roomFor(Edge edge, const PageRect& page) const {
  if (edge == Edge::BOTTOM || !isOpen(Edge::BOTTOM)) {
    return page;
  }
  return PanelEdge::of(Edge::BOTTOM).remainderOf(page, _thickness.at(Edge::BOTTOM));
}

PageRect EdgePanels::freeIn(const PageRect& page) const {
  PageRect free = page;
  for (const auto& [edge, thickness] : _thickness) {
    if (isOpen(edge) && !isOverlay(edge)) {
      free = PanelEdge::of(edge).remainderOf(free, thickness);
    }
  }
  return free;
}

PageRect EdgePanels::gripIn(Edge edge, const PageRect& bounds) const {
  return PanelEdge::of(edge).gripOf(bounds, GRIP);
}

PageRect EdgePanels::contentIn(Edge edge, const PageRect& bounds) const {
  return PanelEdge::of(edge).contentOf(bounds, GRIP);
}
