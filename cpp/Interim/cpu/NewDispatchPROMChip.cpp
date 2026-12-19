#include "NewDispatchPROMChip.hpp"

#include "words/Bits.hpp"


std::string NewDispatchPROMChip::prom() const {
  return "ACSOURCE.NEW";
}

unsigned int NewDispatchPROMChip::dispatchOf(unsigned int dataLines) const {
  return Bits::reversed(dataLines, DATA_LINES) ^ ALL_ONES;
}
