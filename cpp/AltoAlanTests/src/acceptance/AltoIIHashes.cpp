#include "AltoIIHashes.hpp"

#include "cpu/Task.hpp"
#include "words/Word16.hpp"


void AltoIIHashes::addState(FNV1a& hash, const Processor& processor) {
  hash.addWord16(Word16::fromInt((int) processor.onDeckTask()));
  hash.addWord16(Word16::fromInt(processor.onDeckAddress()));
  hash.addWord16(processor.registers().l());
  hash.addWord16(processor.registers().t());
  hash.addWord16(processor.registers().m());
  hash.addWord16(processor.registers().ir());
  hash.addWord16(processor.memoryInterface().mar());
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    hash.addWord16(processor.registers().r(rsel));
  }
}

unsigned int AltoIIHashes::state(const Processor& processor) {
  FNV1a hash;
  addState(hash, processor);
  return hash.hash();
}

unsigned int AltoIIHashes::s(const Processor& processor) {
  FNV1a hash;
  for (int bank = 0; bank < S_BANKS; bank++) {
    for (int rsel = 0; rsel < R_COUNT; rsel++) {
      hash.addWord16(processor.registers().s(bank, rsel));
    }
  }
  return hash.hash();
}

unsigned int AltoIIHashes::memory(const MainMemory& mainMemory) {
  FNV1a hash;
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    hash.addWord16(mainMemory.read(address, Task::EMULATOR, false));
  }
  return hash.hash();
}

unsigned int AltoIIHashes::frame(const FrameBuffer& frame) {
  FNV1a hash;
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      hash.addWord16(frame.word(scanline, word));
    }
  }
  return hash.hash();
}
