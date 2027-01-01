#include "NoUtilityPortDevice.hpp"


void NoUtilityPortDevice::outputLatched(long long cycle, unsigned short word) {
}

unsigned short NoUtilityPortDevice::inputLines(long long cycle) const {
  return UNDRIVEN;
}
