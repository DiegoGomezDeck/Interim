#include "SpeedText.hpp"

#include <cstdio>


static const double MILLION = 1000000;

std::string SpeedText::of(const Speed& speed) {
  char text[64];
  snprintf(text, sizeof(text), "%.1f Mcycles/s · %.2f× real time", speed.cyclesPerSecond() / MILLION, speed.realTimeRatio());
  return text;
}
