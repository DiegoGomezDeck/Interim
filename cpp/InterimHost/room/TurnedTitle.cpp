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

PageRect TurnedTitle::titleOf(const PageRect& screen) const {
  return PageRect(screen.minX() - SPACE, screen.minY(), BAR, lengthOn(screen));
}
