#include "SoundMath.hpp"

#include <cmath>


double SoundMath::decibels(double value) {
  return std::pow(10.0, value / 20);
}

double SoundMath::fall(double seconds, double fallSeconds) {
  return std::exp(-seconds / fallSeconds);
}
