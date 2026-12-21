#include "LaneLocks.hpp"


LaneLocks::LaneLocks(int lanes) :
  _lanes()
{
  for (int lane = 0; lane < lanes; lane++) {
    _lanes.push_back(std::make_unique<std::mutex>());
  }
}

std::mutex* LaneLocks::lane(int index) const {
  return _lanes.at((size_t) index).get();
}

void LaneLocks::lock() {
  for (const std::unique_ptr<std::mutex>& lane : _lanes) {
    lane->lock();
  }
}

void LaneLocks::unlock() {
  for (auto lane = _lanes.rbegin(); lane != _lanes.rend(); ++lane) {
    (*lane)->unlock();
  }
}
