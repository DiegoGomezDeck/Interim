#include "NewDispatchPROMChip.hpp"


std::string NewDispatchPROMChip::prom() const {
  return "ACSOURCE.NEW";
}

unsigned int NewDispatchPROMChip::dispatchOf(unsigned int dataLines) const {
  unsigned int reversed = 0u;
  for (int line = 0; line < DATA_LINES; line++) {
    reversed |= ((dataLines >> line) & 1u) << (DATA_LINES - 1 - line);
  }
  return reversed ^ ALL_ONES;
}
