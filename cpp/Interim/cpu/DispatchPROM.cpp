#include "DispatchPROM.hpp"

#include "words/Bits.hpp"
#include "words/Conversions.hpp"

#include <stdexcept>
#include <string>


DispatchPROM::DispatchPROM(const PROMImages* proms, const DispatchPROMChip* chip)
{
  const std::string prom = chip->prom();
  if (proms->size(prom) != DISPATCHES) {
    throw std::logic_error("a dispatch PROM holds 256 nibbles");
  }
  for (int address = 0; address < DISPATCHES; address++) {
    _dispatches[address] = Conversions::toInt(chip->dispatchOf(proms->read(prom, promAddress(address)) & NIBBLE));
  }
}

int DispatchPROM::promAddress(int address) {
  return Conversions::toInt(Bits::reversed(Conversions::toUnsignedInt(address), ADDRESS_LINES)) ^ ALL_ADDRESS_LINES;
}

int DispatchPROM::read(int address) const {
  return _dispatches[address];
}
