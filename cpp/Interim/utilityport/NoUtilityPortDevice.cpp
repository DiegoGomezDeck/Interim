#include "NoUtilityPortDevice.hpp"


void NoUtilityPortDevice::outputLatched(long long cycle, unsigned short word) {
}

unsigned short NoUtilityPortDevice::inputLines() const {
  return UNDRIVEN;
}
