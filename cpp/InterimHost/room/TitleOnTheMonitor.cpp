#include "TitleOnTheMonitor.hpp"

#include "room/NameSticker.hpp"


bool TitleOnTheMonitor::isTurned() const {
  return false;
}

double TitleOnTheMonitor::gapBeside() const {
  return GAP;
}

double TitleOnTheMonitor::gapAbove() const {
  return GAP;
}

double TitleOnTheMonitor::spaceBeside() const {
  return 0;
}

double TitleOnTheMonitor::spaceAbove() const {
  return 0;
}

double TitleOnTheMonitor::leastMarginBeside() const {
  return GAP;
}

double TitleOnTheMonitor::leastMarginAbove() const {
  return GAP;
}

PageRect TitleOnTheMonitor::titleOf(const PageRect& monitor) const {
  return NameSticker(monitor).place();
}
