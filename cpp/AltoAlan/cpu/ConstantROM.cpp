#include "ConstantROM.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


ConstantROM::ConstantROM(const PROMImages* proms)
{
  for (int address = 0; address < CONSTANTS; address++) {
    _constants[address] = ALL_ONES;
  }
  load(proms, "C0", BUS_0_TO_3);
  load(proms, "C1", BUS_4_TO_7);
  load(proms, "C2", BUS_8_TO_11);
  load(proms, "C3", BUS_12_TO_15);
}

void ConstantROM::load(const PROMImages* proms, const std::string& prom, int firstBit) {
  if (proms->size(prom) != CONSTANTS) {
    throw std::logic_error("a constant PROM holds 256 nibbles");
  }
  for (int address = 0; address < CONSTANTS; address++) {
    const unsigned int nibble = reversed(proms->read(prom, promAddress(address)) & NIBBLE);
    _constants[address] = Word16::fromUnsignedInt(_constants[address] & ~(nibble << (Word16::BITS - NIBBLE_BITS - firstBit)));
  }
}

unsigned int ConstantROM::reversed(unsigned int nibble) {
  unsigned int result = 0u;
  for (int line = 0; line < NIBBLE_BITS; line++) {
    result |= ((nibble >> line) & 1u) << (NIBBLE_BITS - 1 - line);
  }
  return result;
}

int ConstantROM::promAddress(int address) {
  const int promLineOfBit[] = {7, 2, 1, 0, 3, 4, 5, 6};
  int       result          = 0;
  for (int bit = 0; bit < ADDRESS_BITS; bit++) {
    result |= ((address >> bit) & 1) << promLineOfBit[bit];
  }
  return result;
}

unsigned short ConstantROM::read(int address) const {
  return _constants[address];
}
