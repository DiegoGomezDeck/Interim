#include "OldDispatchPROMChip.hpp"


std::string OldDispatchPROMChip::prom() const {
  return "ACSOURCE.OLD";
}

unsigned int OldDispatchPROMChip::dispatchOf(unsigned int dataLines) const {
  return dataLines ^ ALL_ONES;
}
