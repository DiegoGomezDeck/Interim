#include "AltoIIXMSystemType.hpp"

#include "cpu/SpecialFunction1.hpp"
#include "memory/AltoIIMemoryInterface.hpp"


MemoryInterface* AltoIIXMSystemType::newMemoryInterface(MainMemory* mainMemory) const {
  return new AltoIIMemoryInterface(mainMemory);
}

bool AltoIIXMSystemType::blocks(const MicroInstruction& instruction, Task task) const {
  return instruction.f1() == SpecialFunction1::BLOCK;
}

bool AltoIIXMSystemType::clearsWAKEMRT(const MicroInstruction& instruction) const {
  return false;
}
