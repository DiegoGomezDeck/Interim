#include "SteadyClock.hpp"

#include <chrono>


double SteadyClock::seconds() const {
  const std::chrono::duration<double> sinceEpoch = std::chrono::steady_clock::now().time_since_epoch();
  return sinceEpoch.count();
}
