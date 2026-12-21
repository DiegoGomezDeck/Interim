#include "FocusLayout.hpp"

#include "room/ScreenGrid.hpp"


FocusLayout::FocusLayout(const PageRect& page, int, int, const PageSize& alto, double gap) :
  _page(page),
  _alto(alto),
  _gap(gap)
{
}

PageRect FocusLayout::frameOf(int) const {
  return ScreenGrid(_page, 1, _alto, _gap).frameOf(0);
}
