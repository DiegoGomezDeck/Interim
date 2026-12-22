#include "ControlRAM.hpp"

#include "words/Word16.hpp"


const Word16Field ControlRAM::RAM_OR_ROM   = Word16Field(11, 1);
const Word16Field ControlRAM::HALFSEL      = Word16Field(10, 1);
const Word16Field ControlRAM::WORD_ADDRESS = Word16Field(0, 10);

ControlRAM::ControlRAM(const ControlMemoryConfiguration* configuration) :
  _configuration(configuration),
  _selectsROM(false),
  _bank(0),
  _address(0),
  _readsHighHalf(false)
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
  const int banksel = _configuration->banksel(aluOutput);
  _selectsROM       = RAM_OR_ROM.isSetIn(aluOutput);
  _bank             = banksel == BANKSEL_3 ? RAM2 : banksel;
  _address          = WORD_ADDRESS.extractFrom(aluOutput);
  _readsHighHalf    = HALFSEL.isSetIn(aluOutput);
}

unsigned short ControlRAM::readHalfword(const MicroInstructionMemory* rom0, int mpc) const {
  const unsigned int word      = _selectsROM ? rom0->read(mpc).word() : _words[selectedAddress()];
  const unsigned int halfwords = word ^ MicroInstruction::INVERTED_BITS;
  return Word16::fromUnsignedInt(_readsHighHalf ? halfwords >> HALFWORD_BITS : halfwords);
}

void ControlRAM::write(unsigned short high, unsigned short low) {
  if (_selectsROM) {
    return;
  }
  const unsigned int highHalf = high;
  store(selectedAddress(), ((highHalf << HALFWORD_BITS) | low) ^ MicroInstruction::INVERTED_BITS);
}

void ControlRAM::store(int address, unsigned int word) {
  delete _instructions[address];
  _words[address]        = word;
  _instructions[address] = new MicroInstruction(word);
}

int ControlRAM::selectedAddress() const {
  return _bank * BANK_WORDS + _address;
}

const MicroInstruction& ControlRAM::read(int address) const {
  return *_instructions[address];
}

const MicroInstruction& ControlRAM::read(MicroInstructionBank bank, int address) const {
  return read(((int) bank - (int) MicroInstructionBank::RAM0) * BANK_WORDS + address);
}

void ControlRAM::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("words");
  for (int address = 0; address < WORDS; address++) {
    writer->appendWord(Word16::fromUnsignedInt(_words[address] >> HALFWORD_BITS));
    writer->appendWord(Word16::fromUnsignedInt(_words[address]));
  }
  writer->closeBlock();
  writer->writeBool("selectsROM", _selectsROM);
  writer->writeInt("bank", _bank);
  writer->writeInt("address", _address);
  writer->writeBool("readsHighHalf", _readsHighHalf);
}

void ControlRAM::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("words", HALFWORDS * WORDS);
  for (int address = 0; address < WORDS; address++) {
    const unsigned int high = reader->nextWord(Word16::fromUnsignedInt(_words[address] >> HALFWORD_BITS));
    const unsigned int low  = reader->nextWord(Word16::fromUnsignedInt(_words[address]));
    store(address, (high << HALFWORD_BITS) | low);
  }
  reader->closeBlock();
  _selectsROM    = reader->readBool("selectsROM", _selectsROM);
  _bank          = reader->readInt("bank", _bank);
  _address       = reader->readInt("address", _address);
  _readsHighHalf = reader->readBool("readsHighHalf", _readsHighHalf);
}
