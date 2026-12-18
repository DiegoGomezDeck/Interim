#include "PanelChange.hpp"


PanelChange::PanelChange(Kind kind, Edge edge) :
  _kind(kind),
  _edge(edge)
{
}

PanelChange PanelChange::none() {
  return PanelChange(Kind::NONE, Edge::BOTTOM);
}

PanelChange PanelChange::show(Edge edge) {
  return PanelChange(Kind::SHOW, edge);
}

PanelChange PanelChange::hide(Edge edge) {
  return PanelChange(Kind::HIDE, edge);
}

bool PanelChange::isNone() const {
  return _kind == Kind::NONE;
}

void PanelChange::applyTo(EdgePanels* panels) const {
  if (_kind == Kind::SHOW) {
    panels->open(_edge);
  }
  if (_kind == Kind::HIDE) {
    panels->close(_edge);
  }
}

bool PanelChange::operator==(const PanelChange& other) const {
  return _kind == other._kind && (isNone() || _edge == other._edge);
}
