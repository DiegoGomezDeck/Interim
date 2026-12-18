#include "AltoIIMicrocodePROMs.hpp"


int AltoIIMicrocodePROMs::proms() const {
  return PROMS;
}

std::string AltoIIMicrocodePROMs::prom(int index) const {
  switch (index) {
    case 0:
      return "U55";
    case 1:
      return "U64";
    case 2:
      return "U65";
    case 3:
      return "U63";
    case 4:
      return "U53";
    case 5:
      return "U60";
    case 6:
      return "U61";
    default:
      return "U62";
  }
}

int AltoIIMicrocodePROMs::nibbles() const {
  return NIBBLES;
}

int AltoIIMicrocodePROMs::firstAddress(int index) const {
  return 0;
}

int AltoIIMicrocodePROMs::firstBit(int index) const {
  return NIBBLE_BITS * index;
}
