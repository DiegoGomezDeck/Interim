#include "Waiting.hpp"

#include <chrono>
#include <thread>


bool Waiting::until(const std::function<bool()>& condition, int timeoutMillis) {
  const auto start = std::chrono::steady_clock::now();
  while (!condition()) {
    if (std::chrono::steady_clock::now() - start > std::chrono::milliseconds(timeoutMillis)) {
      return false;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
  }
  return true;
}
