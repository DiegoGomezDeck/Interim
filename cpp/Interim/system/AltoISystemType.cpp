#include "AltoISystemType.hpp"

#include "memory/AltoIMemoryInterface.hpp"


MemoryInterface* AltoISystemType::newMemoryInterface(MainMemory* mainMemory) const {
  return new AltoIMemoryInterface(mainMemory);
}

bool AltoISystemType::clearsWAKEMRT(const MicroInstruction& instruction) const {
  return instruction.startsRefresh();
}
