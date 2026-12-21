#include "OverviewLayout.hpp"


OverviewLayout::OverviewLayout(const PageRect& page, int machines, const PageSize& alto, double gap) :
  _grid(page, machines, alto, gap)
{
}

PageRect OverviewLayout::frameOf(int machine) const {
  return _grid.frameOf(machine);
}

std::optional<int> OverviewLayout::machineAt(const PagePoint& point) const {
  return _grid.screenAt(point);
}
