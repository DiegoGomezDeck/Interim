#include "RightPanelLayout.hpp"


RightPanelLayout::RightPanelLayout(const PageRect& area) :
  _area(area)
{
}

PageRect RightPanelLayout::runsButtonFrame() const {
  return PageRect(_area.minX() + SPACING, _area.minY() + SPACING, _area.width() - 2 * SPACING, RUNS_HEIGHT);
}

PageRect RightPanelLayout::infoFrame() const {
  const double top = SPACING + RUNS_HEIGHT + SPACING;
  return PageRect(_area.minX() + SPACING, _area.minY() + top, _area.width() - 2 * SPACING, _area.height() - top - BUTTONS_HEIGHT);
}

PageRect RightPanelLayout::mouseButtonsArea() const {
  return PageRect(_area.minX(), _area.maxY() - BUTTONS_HEIGHT, _area.width(), BUTTONS_HEIGHT);
}
