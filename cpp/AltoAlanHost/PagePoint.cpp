#include "PagePoint.hpp"


PagePoint::PagePoint(double x, double y) :
  _x(x),
  _y(y)
{
}

double PagePoint::x() const {
  return _x;
}

double PagePoint::y() const {
  return _y;
}

bool PagePoint::operator==(const PagePoint& other) const {
  return _x == other._x && _y == other._y;
}
