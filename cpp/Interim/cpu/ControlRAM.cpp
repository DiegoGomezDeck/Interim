#include "ControlRAM.hpp"

#include "words/Word16.hpp"


const Word16Field ControlRAM::BANKSEL      = Word16Field(12, 2);
const Word16Field ControlRAM::RAM_OR_ROM   = Word16Field(11, 1);
const Word16Field ControlRAM::HALFSEL      = Word16Field(10, 1);
const Word16Field ControlRAM::WORD_ADDRESS = Word16Field(0, 10);

ControlRAM::ControlRAM(const ControlMemoryConfiguration* configuration) :
  _configuration(configuration),
  _addressRegister(0)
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
  _addressRegister = aluOutput;
}

bool ControlRAM::selectsROM() const {
  return RAM_OR_ROM.isSetIn(_addressRegister);
}

bool ControlRAM::readsHighHalf() const {
  return HALFSEL.isSetIn(_addressRegister);
}

int ControlRAM::bank() const {
  const int banksel = _configuration->banksel(_addressRegister);
  return banksel == BANKSEL_3 ? RAM2 : banksel;
}

unsigned short ControlRAM::readHalfword(const MicroInstructionMemory* rom0, int mpc) const {
  const unsigned int word      = selectsROM() ? rom0->read(mpc).word() : _words[selectedAddress()];
  const unsigned int halfwords = word ^ MicroInstruction::INVERTED_BITS;
  return Word16::fromUnsignedInt(readsHighHalf() ? halfwords >> HALFWORD_BITS : halfwords);
}

void ControlRAM::write(unsigned short high, unsigned short low) {
  if (selectsROM()) {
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
  return bank() * BANK_WORDS + WORD_ADDRESS.extractFrom(_addressRegister);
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
  writer->writeBool("selectsROM", selectsROM());
  writer->writeInt("bank", bank());
  writer->writeInt("address", WORD_ADDRESS.extractFrom(_addressRegister));
  writer->writeBool("readsHighHalf", readsHighHalf());
}

void ControlRAM::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("words", HALFWORDS * WORDS);
  for (int address = 0; address < WORDS; address++) {
    const unsigned int high = reader->nextWord(Word16::fromUnsignedInt(_words[address] >> HALFWORD_BITS));
    const unsigned int low  = reader->nextWord(Word16::fromUnsignedInt(_words[address]));
    store(address, (high << HALFWORD_BITS) | low);
  }
  reader->closeBlock();
  const bool rom       = reader->readBool("selectsROM", selectsROM());
  const int  savedBank = reader->readInt("bank", bank());
  const int  word      = reader->readInt("address", WORD_ADDRESS.extractFrom(_addressRegister));
  const bool highHalf  = reader->readBool("readsHighHalf", readsHighHalf());
  _addressRegister     = Word16::fromInt(BANKSEL.wordOf(savedBank) | RAM_OR_ROM.wordOf(Word16::bitOf(rom)) | HALFSEL.wordOf(Word16::bitOf(highHalf)) | WORD_ADDRESS.wordOf(word));
}
