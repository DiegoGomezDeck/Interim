#include "CheckConcurrency.hpp"

#include <cstdlib>


int CheckConcurrency::fromTheEnvironment() {
  return of(std::getenv("INTERIM_CONCURRENT_CHECKS"));
}

int CheckConcurrency::of(const char* setting) {
  const int checks = setting == nullptr ? 0 : std::atoi(setting);
  return checks > 0 ? checks : DEFAULT_CHECKS;
}
