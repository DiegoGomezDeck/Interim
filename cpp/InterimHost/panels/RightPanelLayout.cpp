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
  return PageRect(_area.minX() + SPACING, _area.minY() + top, _area.width() - 2 * SPACING, _area.height() - top - SPACING);
}

PageRect RightPanelLayout::printerFrame() const {
  return PageRect(_area.minX() + SPACING, _area.minY() + _area.height() - SPACING - PRINTER_HEIGHT, _area.width() - 2 * SPACING, PRINTER_HEIGHT);
}

PageRect RightPanelLayout::infoFrameAbovePrinter() const {
  const PageRect info = infoFrame();
  return PageRect(info.minX(), info.minY(), info.width(), info.height() - PRINTER_HEIGHT - SPACING);
}
