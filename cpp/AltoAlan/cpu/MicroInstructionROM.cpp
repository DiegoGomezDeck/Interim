#include "MicroInstructionROM.hpp"

#include <stdexcept>


MicroInstructionROM::MicroInstructionROM(const PROMImages* proms)
{
  const unsigned int fromErasedPROMs = ~(F1_HIGH_ORDER_BIT | F2_HIGH_ORDER_BIT | LOAD_L_BIT);
  for (int address = 0; address < WORDS; address++) {
    _words[address] = fromErasedPROMs;
  }
  load(proms, "U55", BITS_0_TO_3);
  load(proms, "U64", BITS_4_TO_7);
  load(proms, "U65", BITS_8_TO_11);
  load(proms, "U63", BITS_12_TO_15);
  load(proms, "U53", BITS_16_TO_19);
  load(proms, "U60", BITS_20_TO_23);
  load(proms, "U61", BITS_24_TO_27);
  load(proms, "U62", BITS_28_TO_31);
  for (int address = 0; address < WORDS; address++) {
    _instructions[address] = new MicroInstruction(_words[address]);
  }
}

MicroInstructionROM::~MicroInstructionROM() {
  for (int address = 0; address < WORDS; address++) {
    delete _instructions[address];
  }
}

void MicroInstructionROM::load(const PROMImages* proms, const std::string& prom, int firstBit) {
  if (proms->size(prom) != WORDS) {
    throw std::logic_error("a microcode PROM holds 1024 nibbles");
  }
  for (int address = 0; address < WORDS; address++) {
    const unsigned int nibble = proms->read(prom, promAddress(address)) & NIBBLE;
    _words[address] ^= nibble << (WORD_BITS - NIBBLE_BITS - firstBit);
  }
}

int MicroInstructionROM::promAddress(int address) {
  return ~address & (WORDS - 1);
}

unsigned int MicroInstructionROM::word(int address) const {
  return _words[address];
}

const MicroInstruction& MicroInstructionROM::read(int address) const {
  return *_instructions[address];
}
