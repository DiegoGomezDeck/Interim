#include "HyTypeStrike.hpp"


HyTypeStrike::HyTypeStrike(double across, double down) :
  _across(across),
  _down(down)
{
}

double HyTypeStrike::across() const {
  return _across;
}

double HyTypeStrike::down() const {
  return _down;
}
