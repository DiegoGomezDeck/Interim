#include "SpeedText.hpp"

#include <cstdio>


static const double MILLION = 1000000;

static const int TEXT_SIZE = 64;

std::string SpeedText::of(const Speed& speed) {
  char text[TEXT_SIZE];
  snprintf(text, sizeof(text), "%.1f Mcycles/s · %.2f× real time", speed.cyclesPerSecond() / MILLION, speed.realTimeRatio());
  return text;
}

std::string SpeedText::withFrameTime(const Speed& speed) {
  char frameTime[TEXT_SIZE];
  snprintf(frameTime, sizeof(frameTime), " · %.1f ms/frame", speed.millisPerFrame());
  return of(speed) + frameTime;
}
