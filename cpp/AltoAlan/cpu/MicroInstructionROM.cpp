#include "MicroInstructionROM.hpp"

#include "cpu/AltoIIMicrocodePROMs.hpp"

#include <stdexcept>


MicroInstructionROM::MicroInstructionROM(const PROMImages* proms)
{
  const AltoIIMicrocodePROMs altoIIMicrocodePROMs;
  assemble(proms, &altoIIMicrocodePROMs);
}

MicroInstructionROM::MicroInstructionROM(const PROMImages* proms, const MicrocodePROMs* microcodePROMs)
{
  assemble(proms, microcodePROMs);
}

void MicroInstructionROM::assemble(const PROMImages* proms, const MicrocodePROMs* microcodePROMs) {
  const unsigned int fromErasedPROMs = ~(F1_HIGH_ORDER_BIT | F2_HIGH_ORDER_BIT | LOAD_L_BIT);
  for (int address = 0; address < WORDS; address++) {
    _words[address] = fromErasedPROMs;
  }
  for (int prom = 0; prom < microcodePROMs->proms(); prom++) {
    load(proms, microcodePROMs, prom);
  }
  for (int address = 0; address < WORDS; address++) {
    _instructions[address] = new MicroInstruction(_words[address]);
  }
}

MicroInstructionROM::~MicroInstructionROM() {
  for (int address = 0; address < WORDS; address++) {
    delete _instructions[address];
  }
}

void MicroInstructionROM::load(const PROMImages* proms, const MicrocodePROMs* microcodePROMs, int prom) {
  const std::string name    = microcodePROMs->prom(prom);
  const int         nibbles = microcodePROMs->nibbles();
  const int         first   = microcodePROMs->firstAddress(prom);
  const int         shift   = WORD_BITS - NIBBLE_BITS - microcodePROMs->firstBit(prom);
  if (proms->size(name) != nibbles) {
    throw std::logic_error("a microcode PROM holds " + std::to_string(nibbles) + " nibbles");
  }
  for (int address = 0; address < nibbles; address++) {
    const unsigned int nibble = proms->read(name, ~address & (nibbles - 1)) & NIBBLE;
    _words[first + address] ^= nibble << shift;
  }
}

unsigned int MicroInstructionROM::word(int address) const {
  return _words[address];
}

const MicroInstruction& MicroInstructionROM::read(int address) const {
  return *_instructions[address];
}
