#include "ControlRAM.hpp"


const Word16Field ControlRAM::WORD_ADDRESS = Word16Field(0, 10);

ControlRAM::ControlRAM() :
  _address(0)
{
  for (int address = 0; address < WORDS; address++) {
    _words[address]        = 0;
    _instructions[address] = new MicroInstruction(_words[address]);
  }
}

ControlRAM::~ControlRAM() {
  for (int address = 0; address < WORDS; address++) {
    delete _instructions[address];
  }
}

void ControlRAM::loadAddress(unsigned short aluOutput) {
  _address = WORD_ADDRESS.extractFrom(aluOutput);
}

void ControlRAM::write(unsigned short high, unsigned short low) {
  delete _instructions[_address];
  _words[_address]        = microInstructionWord(high, low);
  _instructions[_address] = new MicroInstruction(_words[_address]);
}

unsigned int ControlRAM::microInstructionWord(unsigned short high, unsigned short low) {
  const unsigned int invertedBits = F1_HIGH_ORDER_BIT | F2_HIGH_ORDER_BIT | LOAD_L_BIT;
  return (((unsigned int) high << HALFWORD_BITS) | low) ^ invertedBits;
}

const MicroInstruction& ControlRAM::read(int address) const {
  return *_instructions[address];
}
