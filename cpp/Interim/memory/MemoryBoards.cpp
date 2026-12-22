#include "MemoryBoards.hpp"

#include "memory/HammingCode.hpp"
#include "words/Word16.hpp"


MemoryBoards::MemoryBoards() {
  for (int address = 0; address < WORDS; address++) {
    _words[address] = 0;
  }
  for (int doubleWord = 0; doubleWord < WORDS >> DOUBLE_WORD_SHIFT; doubleWord++) {
    _checkBits[doubleWord] = HammingCode::checkBits(0u);
  }
}

unsigned short MemoryBoards::read(int address) const {
  return _words[address];
}

void MemoryBoards::write(int address, unsigned short word) {
  _words[address] = word;
}

unsigned int MemoryBoards::readDoubleWord(int address) const {
  const unsigned int evenWord = read(address & ~ODD_WORD);
  const unsigned int oddWord  = read(address | ODD_WORD);
  return evenWord << Word16::BITS | oddWord;
}

void MemoryBoards::writeDoubleWord(int address, unsigned int doubleWord, unsigned short checkBits) {
  write(address & ~ODD_WORD, Word16::fromUnsignedInt(doubleWord >> Word16::BITS));
  write(address | ODD_WORD, Word16::fromUnsignedInt(doubleWord));
  writeCheckBits(address, checkBits);
}

unsigned short MemoryBoards::readCheckBits(int address) const {
  return _checkBits[address >> DOUBLE_WORD_SHIFT];
}

void MemoryBoards::writeCheckBits(int address, unsigned short checkBits) {
  _checkBits[address >> DOUBLE_WORD_SHIFT] = checkBits;
}

void MemoryBoards::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("words");
  for (int address = 0; address < WORDS; address++) {
    writer->appendWord(_words[address]);
  }
  writer->closeBlock();
  writer->openBlock("checkBits");
  for (int doubleWord = 0; doubleWord < WORDS >> DOUBLE_WORD_SHIFT; doubleWord++) {
    writer->appendWord(_checkBits[doubleWord]);
  }
  writer->closeBlock();
}

void MemoryBoards::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("words", WORDS);
  for (int address = 0; address < WORDS; address++) {
    _words[address] = reader->nextWord(_words[address]);
  }
  reader->closeBlock();
  reader->openBlock("checkBits", WORDS >> DOUBLE_WORD_SHIFT);
  for (int doubleWord = 0; doubleWord < WORDS >> DOUBLE_WORD_SHIFT; doubleWord++) {
    _checkBits[doubleWord] = reader->nextWord(_checkBits[doubleWord]);
  }
  reader->closeBlock();
}
