#include "TitleAbove.hpp"


bool TitleAbove::isTurned() const {
  return false;
}

double TitleAbove::gapBeside() const {
  return GAP;
}

double TitleAbove::gapAbove() const {
  return BAR;
}

double TitleAbove::spaceBeside() const {
  return 0;
}

double TitleAbove::spaceAbove() const {
  return BAR;
}

double TitleAbove::leastMarginBeside() const {
  return 0;
}

double TitleAbove::leastMarginAbove() const {
  return 0;
}

PageRect TitleAbove::titleOf(const PageRect& screen) const {
  return PageRect(screen.minX(), screen.minY() - BAR, lengthOn(screen), BAR);
}
