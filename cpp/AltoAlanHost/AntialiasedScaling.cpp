#include "AntialiasedScaling.hpp"


double AntialiasedScaling::pointsPerAltoPoint(double fitting, double pixelsPerPoint) const {
  return fitting;
}

bool AntialiasedScaling::isSmooth() const {
  return true;
}

PageRect AntialiasedScaling::screenViewFrame(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const {
  return free;
}
