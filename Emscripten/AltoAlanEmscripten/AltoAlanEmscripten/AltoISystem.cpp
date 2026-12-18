#include "AltoISystem.hpp"

#include "memory/AltoIMainMemory.hpp"


const MicrocodePROMs& AltoISystem::microcodePROMs() const {
  return _microcodePROMs;
}

const ConstantPROMs& AltoISystem::constantPROMs() const {
  return _constantPROMs;
}

const SystemType& AltoISystem::systemType() const {
  return _systemType;
}

MainMemory* AltoISystem::newMainMemory(IOArea* ioArea) const {
  return new AltoIMainMemory(ioArea);
}

std::string AltoISystem::promFolder() const {
  return "AltoI";
}
