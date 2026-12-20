#include "AltoISystemType.hpp"

#include "cpu/SpecialFunction1.hpp"
#include "memory/AltoIMemoryInterface.hpp"


MemoryInterface* AltoISystemType::newMemoryInterface(MainMemory* mainMemory) const {
  return new AltoIMemoryInterface(mainMemory);
}

bool AltoISystemType::blocks(const MicroInstruction& instruction, Task task) const {
  return instruction.f1() == SpecialFunction1::BLOCK;
}

bool AltoISystemType::clearsWAKEMRT(const MicroInstruction& instruction) const {
  return instruction.startsRefresh();
}
