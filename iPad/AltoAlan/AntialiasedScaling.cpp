#include "AntialiasedScaling.hpp"


double AntialiasedScaling::pointsPerAltoPoint(double fitting, double pixelsPerPoint) const {
  return fitting;
}

bool AntialiasedScaling::isSmooth() const {
  return true;
}
