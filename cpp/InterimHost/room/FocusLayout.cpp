#include "FocusLayout.hpp"

#include "room/ScreenGrid.hpp"


FocusLayout::FocusLayout(const PageRect& page, int machines, int focused, const PageSize& alto, double gap, double caption) :
  _page(page),
  _machines(machines),
  _focused(focused),
  _alto(alto),
  _gap(gap),
  _caption(caption),
  _strip(ThumbnailStrip::of(page.size(), machines))
{
}

PageRect FocusLayout::frameOf(int machine) const {
  return gridOf(machine).frameOf(placeOf(machine));
}

PageRect FocusLayout::captionOf(int machine) const {
  return gridOf(machine).captionOf(placeOf(machine));
}

std::optional<int> FocusLayout::machineAt(const PagePoint& point) const {
  for (int machine = 0; machine < _machines; machine++) {
    if (frameOf(machine).contains(point) || captionOf(machine).contains(point)) {
      return machine;
    }
  }
  return std::nullopt;
}

ScreenGrid FocusLayout::gridOf(int machine) const {
  if (machine == _focused) {
    return ScreenGrid(_strip.focusAreaOf(_page, _gap), 1, _alto, _gap, _caption);
  }
  return ScreenGrid(_strip.stripOf(_page), _machines - 1, _alto, _gap, _caption);
}

int FocusLayout::placeOf(int machine) const {
  if (machine == _focused) {
    return FOCUSED_PLACE;
  }
  return thumbnailOf(machine);
}

int FocusLayout::thumbnailOf(int machine) const {
  if (machine < _focused) {
    return machine;
  }
  return machine - 1;
}
