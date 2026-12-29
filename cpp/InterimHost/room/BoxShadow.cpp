#include "BoxShadow.hpp"


static const double TO_THE_RIGHT = 5;
static const double DOWN         = 6;
static const double BLUR         = 7;

BoxShadow::BoxShadow(double unit) :
  _unit(unit)
{
}

BoxShadow BoxShadow::none() {
  return BoxShadow(0);
}

bool BoxShadow::isNone() const {
  return _unit == 0;
}

double BoxShadow::x() const {
  return TO_THE_RIGHT * _unit;
}

double BoxShadow::y() const {
  return DOWN * _unit;
}

double BoxShadow::blur() const {
  return BLUR * _unit;
}

BoxShadow BoxShadow::scaledBy(double scale) const {
  return BoxShadow(_unit * scale);
}
