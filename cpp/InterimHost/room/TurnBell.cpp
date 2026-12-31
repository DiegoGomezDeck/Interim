#include "TurnBell.hpp"

#include <thread>


TurnBell::TurnBell() :
  _rings(0),
  _sleepers(0),
  _mutex(),
  _rung()
{
}

long long TurnBell::rings() const {
  return _rings;
}

void TurnBell::ring() {
  _rings++;
  if (_sleepers > 0) {
    const std::lock_guard<std::mutex> locked(_mutex);
    _rung.notify_all();
  }
}

void TurnBell::awaitRingAfter(long long ring) {
  if (!yieldUntilRungAfter(ring)) {
    sleepUntilRungAfter(ring);
  }
}

bool TurnBell::yieldUntilRungAfter(long long ring) const {
  const std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now() + LONGEST_YIELD;
  while (_rings <= ring) {
    if (std::chrono::steady_clock::now() >= end) {
      return false;
    }
    std::this_thread::yield();
  }
  return true;
}

void TurnBell::sleepUntilRungAfter(long long ring) {
  std::unique_lock<std::mutex> locked(_mutex);
  _sleepers++;
  _rung.wait(locked, [this, ring]() { return _rings > ring; });
  _sleepers--;
}
