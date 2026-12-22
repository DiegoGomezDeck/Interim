#include "OverviewLayout.hpp"


OverviewLayout::OverviewLayout(const PageRect& page, int machines, const PageSize& alto, double gap, double caption) :
  _grid(page, machines, alto, gap, caption)
{
}

PageRect OverviewLayout::frameOf(int machine) const {
  return _grid.frameOf(machine);
}

PageRect OverviewLayout::captionOf(int machine) const {
  return _grid.captionOf(machine);
}

std::optional<int> OverviewLayout::machineAt(const PagePoint& point) const {
  return _grid.screenAt(point);
}
