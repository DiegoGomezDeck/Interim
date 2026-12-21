#include "FocusLayout.hpp"

#include "room/ScreenGrid.hpp"


FocusLayout::FocusLayout(const PageRect& page, int machines, int focused, const PageSize& alto, double gap) :
  _page(page),
  _machines(machines),
  _focused(focused),
  _alto(alto),
  _gap(gap),
  _strip(ThumbnailStrip::of(page.size(), machines))
{
}

PageRect FocusLayout::frameOf(int machine) const {
  if (machine == _focused) {
    return ScreenGrid(_strip.focusAreaOf(_page, _gap), 1, _alto, _gap).frameOf(0);
  }
  return ScreenGrid(_strip.stripOf(_page), _machines - 1, _alto, _gap).frameOf(thumbnailOf(machine));
}

int FocusLayout::thumbnailOf(int machine) const {
  if (machine < _focused) {
    return machine;
  }
  return machine - 1;
}
