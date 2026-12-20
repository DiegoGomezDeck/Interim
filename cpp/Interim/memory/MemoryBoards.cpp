#include "MemoryBoards.hpp"


MemoryBoards::MemoryBoards() {
  for (int address = 0; address < WORDS; address++) {
    _words[address] = 0;
  }
}

unsigned short MemoryBoards::read(int address) const {
  return _words[address];
}

void MemoryBoards::write(int address, unsigned short word) {
  _words[address] = word;
}
