#include "DispatchPROM.hpp"

#include "cpu/PROMNibbles.hpp"
#include "words/Bits.hpp"
#include "words/Conversions.hpp"

#include <string>


DispatchPROM::DispatchPROM(const PROMImages* proms, const DispatchPROMChip* chip)
{
  const std::string prom = chip->prom();
  PROMNibbles::require(proms, prom, DISPATCHES, "dispatch");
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
