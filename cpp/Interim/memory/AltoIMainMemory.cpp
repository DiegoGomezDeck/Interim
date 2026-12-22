#include "AltoIMainMemory.hpp"


AltoIMainMemory::AltoIMainMemory(IOArea* ioArea) :
  _ioArea(ioArea)
{
  for (int address = 0; address < MemoryMap::FIRST_IO_ADDRESS; address++) {
    _words[address] = 0;
  }
}

unsigned short AltoIMainMemory::read(int address) const {
  if (MemoryMap::isIOAddress(address)) {
    return _ioArea->read(address);
  }
  return _words[address];
}

void AltoIMainMemory::write(int address, unsigned short word) {
  if (MemoryMap::isIOAddress(address)) {
    _ioArea->write(address, word);
  } else {
    _words[address] = word;
  }
}

unsigned short AltoIMainMemory::read(int address, Task task, bool extended) const {
  return read(address);
}

void AltoIMainMemory::write(int address, unsigned short word, Task task, bool extended) {
  write(address, word);
}

void AltoIMainMemory::bootstrap() {
}

void AltoIMainMemory::reference(int address, Task task, bool extended, bool refresh) {
}

void AltoIMainMemory::clockWAKEPART() {
}

void AltoIMainMemory::connectPARTWakeup(PARTWakeup* wakeup) {
}

void AltoIMainMemory::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("words");
  for (int address = 0; address < MemoryMap::FIRST_IO_ADDRESS; address++) {
    writer->appendWord(_words[address]);
  }
  writer->closeBlock();
}

void AltoIMainMemory::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("words", MemoryMap::FIRST_IO_ADDRESS);
  for (int address = 0; address < MemoryMap::FIRST_IO_ADDRESS; address++) {
    _words[address] = reader->nextWord(_words[address]);
  }
  reader->closeBlock();
}
