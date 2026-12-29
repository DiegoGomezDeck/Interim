#include "RowLanes.hpp"


RowLanes::RowLanes(double above, double below, double beside) :
  _above(above),
  _below(below),
  _beside(beside)
{
}

RowLanes RowLanes::none() {
  return RowLanes(0, 0, 0);
}

double RowLanes::above() const {
  return _above;
}

double RowLanes::below() const {
  return _below;
}

double RowLanes::beside() const {
  return _beside;
}

double RowLanes::height() const {
  return _above + _below;
}

PageRect RowLanes::between(const PageRect& page) const {
  return PageRect(page.minX(), page.minY() + _above, page.width() - _beside, page.height() - height());
}
