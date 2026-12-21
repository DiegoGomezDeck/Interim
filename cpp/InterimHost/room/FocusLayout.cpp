#include "FocusLayout.hpp"

#include "panels/Edge.hpp"
#include "panels/PanelEdge.hpp"
#include "room/ScreenGrid.hpp"

#include <cmath>


FocusLayout::FocusLayout(const PageRect& page, int machines, int focused, const PageSize& alto, double gap) :
  _page(page),
  _machines(machines),
  _focused(focused),
  _alto(alto),
  _gap(gap)
{
}

PageRect FocusLayout::frameOf(int machine) const {
  if (machine == _focused) {
    return ScreenGrid(focusArea(), 1, _alto, _gap).frameOf(0);
  }
  return ScreenGrid(strip(), _machines - 1, _alto, _gap).frameOf(thumbnailOf(machine));
}

bool FocusLayout::isRoomOfOne() const {
  return _machines == 1;
}

double FocusLayout::stripThickness() const {
  return std::floor(_page.height() * STRIP_SHARE);
}

PageRect FocusLayout::focusArea() const {
  if (isRoomOfOne()) {
    return _page;
  }
  return PanelEdge::of(Edge::BOTTOM).remainderOf(_page, stripThickness() + _gap);
}

PageRect FocusLayout::strip() const {
  return PanelEdge::of(Edge::BOTTOM).stripOf(_page, stripThickness());
}

int FocusLayout::thumbnailOf(int machine) const {
  if (machine < _focused) {
    return machine;
  }
  return machine - 1;
}
