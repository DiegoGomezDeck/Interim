#include "SpeedText.hpp"

#include "SharedMath.hpp"


static const double MILLION = 1000000;

std::string SpeedText::of(const Speed& speed) {
  return withOneDecimal(speed.cyclesPerSecond() / MILLION) + " Mcycles/s · " + ratio(speed) + " real time";
}

std::string SpeedText::ratio(const Speed& speed) {
  return withTwoDecimals(speed.realTimeRatio()) + "×";
}

std::string SpeedText::withFrameTime(const Speed& speed) {
  return of(speed) + " · " + withOneDecimal(speed.millisPerFrame()) + " ms/frame";
}

std::string SpeedText::withOneDecimal(double value) {
  const int tenths = SharedMath::roundToInt(value * 10);
  return std::to_string(tenths / 10) + "." + std::to_string(tenths % 10);
}

std::string SpeedText::withTwoDecimals(double value) {
  const int hundredths = SharedMath::roundToInt(value * 100);
  return std::to_string(hundredths / 100) + "." + std::to_string(hundredths / 10 % 10) + std::to_string(hundredths % 10);
}
