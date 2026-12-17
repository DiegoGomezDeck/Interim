#include "MainMemory.hpp"


MainMemory::MainMemory(IOArea* ioArea) :
  _ioArea(ioArea)
{
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    _words[address] = 0;
  }
}

bool MainMemory::isIOArea(int address) {
  return address >= FIRST_IO_ADDRESS;
}

unsigned short MainMemory::read(int address) const {
  if (isIOArea(address)) {
    return _ioArea->read(address);
  }
  return _words[address];
}

void MainMemory::write(int address, unsigned short word) {
  if (isIOArea(address)) {
    _ioArea->write(address, word);
  } else {
    _words[address] = word;
  }
}
