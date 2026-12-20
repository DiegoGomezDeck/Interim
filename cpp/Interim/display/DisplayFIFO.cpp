#include "DisplayFIFO.hpp"


DisplayFIFO::DisplayFIFO() :
  _readAddress(0),
  _writeAddress(0)
{
  for (int address = 0; address < RAM_WORDS; address++) {
    _ram[address] = 0;
  }
}

int DisplayFIFO::count() const {
  return (_writeAddress - _readAddress + RAM_WORDS) % RAM_WORDS;
}

bool DisplayFIFO::isEmpty() const {
  return count() == 0;
}

bool DisplayFIFO::isFull() const {
  return count() >= FULL_WORDS;
}

void DisplayFIFO::load(unsigned short word) {
  _ram[_writeAddress] = word;
  _writeAddress       = (_writeAddress + 1) % RAM_WORDS;
}

unsigned short DisplayFIFO::take() {
  const unsigned short word = _ram[_readAddress];
  _readAddress = (_readAddress + 1) % RAM_WORDS;
  return word;
}

void DisplayFIFO::clear() {
  _readAddress  = 0;
  _writeAddress = 0;
}

void DisplayFIFO::saveTo(SnapshotWriter* writer) const {
  for (int address = 0; address < RAM_WORDS; address++) {
    writer->writeWord(_ram[address]);
  }
  writer->writeInt(_readAddress);
  writer->writeInt(_writeAddress);
}

void DisplayFIFO::restoreFrom(SnapshotReader* reader) {
  for (int address = 0; address < RAM_WORDS; address++) {
    _ram[address] = reader->readWord();
  }
  _readAddress  = reader->readInt();
  _writeAddress = reader->readInt();
}
