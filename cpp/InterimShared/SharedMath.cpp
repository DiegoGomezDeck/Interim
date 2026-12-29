#include "SharedMath.hpp"

#include "SharedConversions.hpp"

#include <math.h>


double SharedMath::round(double value) {
  const double size    = fabs(value);
  const double whole   = floor(size);
  const double rounded = size - whole >= 0.5 ? whole + 1 : whole;
  return value < 0 ? -rounded : rounded;
}

int SharedMath::roundToInt(double value) {
  return SharedConversions::truncated(round(value));
}
