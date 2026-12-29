#include "SpeedBars.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


SpeedBars::SpeedBars() :
  _speeds()
{
}

void SpeedBars::add(const Speed& speed) {
  _speeds.push_back(speed);
  if (size() > BARS) {
    _speeds.erase(_speeds.begin() + OLDEST);
  }
}

void SpeedBars::clear() {
  _speeds.clear();
}

int SpeedBars::size() const {
  return SharedConversions::toInt(_speeds.size());
}

const Speed& SpeedBars::speedOf(int bar) const {
  return _speeds.at(SharedConversions::toIndex(bar));
}

double SpeedBars::heightOf(int bar) const {
  return std::min(speedOf(bar).realTimeRatio(), REAL_TIME);
}

bool SpeedBars::isBelowRealTime(int bar) const {
  return speedOf(bar).isBelowRealTime();
}

double SpeedBars::averageHeightFrom(int first) const {
  if (first >= size()) {
    return 0;
  }
  double heights = 0;
  for (int bar = first; bar < size(); bar++) {
    heights += heightOf(bar);
  }
  return heights / (size() - first);
}
