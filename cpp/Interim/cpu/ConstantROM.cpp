#include "ConstantROM.hpp"

#include "cpu/AltoIIConstantPROMs.hpp"
#include "words/Bits.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


ConstantROM::ConstantROM(const PROMImages* proms)
{
  const AltoIIConstantPROMs altoIIConstantPROMs;
  assemble(proms, &altoIIConstantPROMs);
}

ConstantROM::ConstantROM(const PROMImages* proms, const ConstantPROMs* constantPROMs)
{
  assemble(proms, constantPROMs);
}

void ConstantROM::assemble(const PROMImages* proms, const ConstantPROMs* constantPROMs) {
  for (int address = 0; address < CONSTANTS; address++) {
    _constants[address] = 0;
  }
  for (int prom = 0; prom < PROMS; prom++) {
    load(proms, constantPROMs, prom);
  }
}

void ConstantROM::load(const PROMImages* proms, const ConstantPROMs* constantPROMs, int prom) {
  const std::string name  = constantPROMs->prom(prom);
  const int         shift = Word16::BITS - NIBBLE_BITS - NIBBLE_BITS * prom;
  if (proms->size(name) != CONSTANTS) {
    throw std::logic_error("a constant PROM holds 256 nibbles");
  }
  for (int address = 0; address < CONSTANTS; address++) {
    const unsigned int nibble = Bits::reversed(constantPROMs->bits(proms->read(name, promAddress(address)) & NIBBLE), NIBBLE_BITS);
    _constants[address] = Word16::fromUnsignedInt(_constants[address] | (nibble << shift));
  }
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
