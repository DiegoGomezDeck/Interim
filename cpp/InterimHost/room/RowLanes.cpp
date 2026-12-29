#include "RowLanes.hpp"


RowLanes::RowLanes(double above, double below) :
  _above(above),
  _below(below)
{
}

RowLanes RowLanes::none() {
  return RowLanes(0, 0);
}

double RowLanes::above() const {
  return _above;
}

double RowLanes::below() const {
  return _below;
}

double RowLanes::height() const {
  return _above + _below;
}

PageRect RowLanes::between(const PageRect& page) const {
  return PageRect(page.minX(), page.minY() + _above, page.width(), page.height() - height());
}
