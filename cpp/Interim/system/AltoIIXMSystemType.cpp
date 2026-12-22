#include "AltoIIXMSystemType.hpp"

#include "memory/AltoIIMemoryInterface.hpp"


MemoryInterface* AltoIIXMSystemType::newMemoryInterface(MainMemory* mainMemory) const {
  return new AltoIIMemoryInterface(mainMemory);
}

bool AltoIIXMSystemType::clearsWAKEMRT(const MicroInstruction& instruction) const {
  return false;
}
