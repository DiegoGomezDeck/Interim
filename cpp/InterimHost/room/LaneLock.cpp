#include "LaneLock.hpp"


void LaneLock::lock() {
  const std::lock_guard<std::mutex> turn(_turn);
  _lane.lock();
}

bool LaneLock::try_lock() {
  return _lane.try_lock();
}

void LaneLock::unlock() {
  _lane.unlock();
}
