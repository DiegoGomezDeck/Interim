#include "EdgePanels.hpp"

#include "panels/PanelEdge.hpp"


void EdgePanels::add(Edge edge, double thickness) {
  _thickness[edge] = thickness;
}

void EdgePanels::addOverlay(Edge edge, double thickness) {
  add(edge, thickness);
  _overlays[edge] = true;
}

void EdgePanels::resize(Edge edge, double thickness) {
  if (has(edge)) {
    _thickness[edge] = thickness;
  }
}

void EdgePanels::lay(Edge edge, Edge side) {
  _sides[edge] = side;
}

Edge EdgePanels::sideOf(Edge edge) const {
  return _sides.count(edge) == 0 ? edge : _sides.at(edge);
}

bool EdgePanels::has(Edge edge) const {
  return _thickness.count(edge) > 0;
}

bool EdgePanels::isOverlay(Edge edge) const {
  return _overlays.count(edge) > 0;
}

bool EdgePanels::isOpen(Edge edge) const {
  return _open.count(edge) > 0;
}

void EdgePanels::open(Edge edge) {
  if (has(edge)) {
    _open[edge] = true;
  }
}

void EdgePanels::close(Edge edge) {
  _open.erase(edge);
}

void EdgePanels::hold(Edge edge, bool besideTheRoom) {
  _held[edge] = besideTheRoom;
}

void EdgePanels::release(Edge edge) {
  _held.erase(edge);
}

bool EdgePanels::holdsAny() const {
  return !_held.empty();
}

bool EdgePanels::takesRoom(Edge edge) const {
  return !isOverlay(edge) || (_held.count(edge) > 0 && _held.at(edge));
}

PageRect EdgePanels::frameIn(Edge edge, const PageRect& page) const {
  const PanelEdge& panelEdge = PanelEdge::of(sideOf(edge));
  const PageRect   room      = roomFor(edge, page);
  const double     thickness = _thickness.at(edge);
  return isOpen(edge) ? panelEdge.stripOf(room, thickness) : panelEdge.stripBeyond(room, thickness);
}

PageRect EdgePanels::roomFor(Edge edge, const PageRect& page) const {
  if (!isOpen(edge) && sideOf(edge) == Edge::BOTTOM) {
    return page;
  }
  PageRect room = page;
  for (const auto& [below, thickness] : _thickness) {
    if (below == edge && isOpen(edge)) {
      return room;
    }
    if (isOpen(below) && sideOf(below) == Edge::BOTTOM) {
      room = PanelEdge::of(Edge::BOTTOM).remainderOf(room, thickness);
    }
  }
  return room;
}

PageRect EdgePanels::freeIn(const PageRect& page) const {
  PageRect free = page;
  for (const auto& [edge, thickness] : _thickness) {
    if (isOpen(edge) && takesRoom(edge)) {
      free = PanelEdge::of(sideOf(edge)).remainderOf(free, thickness);
    }
  }
  return free;
}

PageRect EdgePanels::uncoveredIn(const PageRect& page) const {
  PageRect uncovered = page;
  for (const auto& [edge, thickness] : _thickness) {
    if (isOpen(edge)) {
      uncovered = PanelEdge::of(sideOf(edge)).remainderOf(uncovered, thickness);
    }
  }
  return uncovered;
}

double EdgePanels::gripOf(Edge edge) const {
  return isOverlay(edge) ? OVERLAY_GRIP : GRIP;
}

double EdgePanels::reachOf(Edge edge) const {
  return isOverlay(edge) ? 0 : GAP_BEFORE_KEYS;
}

PageRect EdgePanels::gripIn(Edge edge, const PageRect& bounds) const {
  return PanelEdge::of(sideOf(edge)).gripOf(bounds, gripOf(edge) + reachOf(edge));
}

PageRect EdgePanels::contentIn(Edge edge, const PageRect& bounds) const {
  return PanelEdge::of(sideOf(edge)).contentOf(bounds, gripOf(edge));
}
