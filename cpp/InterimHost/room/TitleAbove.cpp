#include "TitleAbove.hpp"


bool TitleAbove::isTurned() const {
  return false;
}

double TitleAbove::gapBeside() const {
  return GAP;
}

double TitleAbove::gapAbove() const {
  return SPACE;
}

PageRect TitleAbove::titleOf(const PageRect& screen) const {
  return PageRect(screen.minX(), screen.minY() - SPACE, lengthOn(screen), BAR);
}
