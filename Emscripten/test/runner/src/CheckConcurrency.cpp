#include "CheckConcurrency.hpp"

#include <cstdlib>
#include <thread>


int CheckConcurrency::fromTheEnvironment() {
  return of(std::getenv("INTERIM_CONCURRENT_CHECKS"), std::thread::hardware_concurrency());
}

int CheckConcurrency::of(const char* setting, unsigned cores) {
  const int checks = setting == nullptr ? 0 : std::atoi(setting);
  if (checks > 0) {
    return checks;
  }
  return cores == 0 ? CHECKS_WITHOUT_ANY_CORE : CHECKS_PER_CORE * static_cast<int>(cores);
}
