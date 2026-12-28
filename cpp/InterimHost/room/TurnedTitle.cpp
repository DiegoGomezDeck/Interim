#include "TurnedTitle.hpp"


bool TurnedTitle::isTurned() const {
  return true;
}

double TurnedTitle::gapBeside() const {
  return SPACE;
}

double TurnedTitle::gapAbove() const {
  return GAP;
}

double TurnedTitle::spaceBeside() const {
  return SPACE;
}

double TurnedTitle::spaceAbove() const {
  return 0;
}

double TurnedTitle::leastMarginBeside() const {
  return 0;
}

double TurnedTitle::leastMarginAbove() const {
  return 0;
}

PageRect TurnedTitle::titleOf(const PageRect& screen) const {
  return PageRect(screen.minX() - SPACE, screen.minY(), BAR, lengthOn(screen));
}
