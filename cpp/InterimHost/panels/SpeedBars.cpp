#include "SpeedBars.hpp"

#include <algorithm>


SpeedBars::SpeedBars() :
  _speeds()
{
}

void SpeedBars::add(const Speed& speed) {
  _speeds.push_back(speed);
  if (size() > BARS) {
    _speeds.pop_front();
  }
}

void SpeedBars::clear() {
  _speeds.clear();
}

int SpeedBars::size() const {
  return static_cast<int>(_speeds.size());
}

const Speed& SpeedBars::speedOf(int bar) const {
  return _speeds.at(static_cast<size_t>(bar));
}

double SpeedBars::heightOf(int bar) const {
  return std::min(speedOf(bar).realTimeRatio(), REAL_TIME);
}

bool SpeedBars::isBelowRealTime(int bar) const {
  return speedOf(bar).isBelowRealTime();
}

double SpeedBars::averageHeight() const {
  if (_speeds.empty()) {
    return 0;
  }
  double heights = 0;
  for (int bar = 0; bar < size(); bar++) {
    heights += heightOf(bar);
  }
  return heights / size();
}
