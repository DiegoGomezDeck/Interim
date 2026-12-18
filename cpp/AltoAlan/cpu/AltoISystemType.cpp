#include "AltoISystemType.hpp"

#include "cpu/SpecialFunction1.hpp"
#include "memory/AltoIMemoryInterface.hpp"


MemoryInterface* AltoISystemType::newMemoryInterface(MainMemory* mainMemory) const {
  return new AltoIMemoryInterface(mainMemory);
}

bool AltoISystemType::blocks(const MicroInstruction& instruction, Task task) const {
  return instruction.f1() == SpecialFunction1::BLOCK || refreshes(instruction, task);
}

bool AltoISystemType::refreshes(const MicroInstruction& instruction, Task task) {
  return task == Task::MRT && instruction.f1() == SpecialFunction1::LOAD_MAR && instruction.rsel() == R37;
}
