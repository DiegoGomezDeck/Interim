#include "HiddenTitle.hpp"


HiddenTitle::HiddenTitle(const TitlePlace& title) :
  _title(title)
{
}

bool HiddenTitle::isTurned() const {
  return _title.isTurned();
}

double HiddenTitle::gapBeside() const {
  return _title.gapBeside();
}

double HiddenTitle::gapAbove() const {
  return _title.gapAbove();
}

double HiddenTitle::spaceBeside() const {
  return 0;
}

double HiddenTitle::spaceAbove() const {
  return 0;
}

double HiddenTitle::leastMarginBeside() const {
  return gapBeside();
}

double HiddenTitle::leastMarginAbove() const {
  return gapAbove();
}

PageRect HiddenTitle::titleOf(const PageRect& screen) const {
  return _title.titleOf(screen);
}
