#include "LongAcceptanceTests.hpp"

#include <cstdlib>


bool LongAcceptanceTests::requested() {
  return std::getenv(VARIABLE) != nullptr;
}
