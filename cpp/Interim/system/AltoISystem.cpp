#include "AltoISystem.hpp"

#include "input/AltoIInputDevices.hpp"
#include "memory/AltoIMainMemory.hpp"


const MicrocodePROMs& AltoISystem::microcodePROMs() const {
  return _microcodePROMs;
}

const ConstantPROMs& AltoISystem::constantPROMs() const {
  return _constantPROMs;
}

const DispatchPROMChip& AltoISystem::dispatchPROMChip() const {
  return _dispatchPROMChip;
}

const SystemType& AltoISystem::systemType() const {
  return _systemType;
}

MainMemory* AltoISystem::newMainMemory(IOArea* ioArea) const {
  return new AltoIMainMemory(ioArea);
}

InputDevices* AltoISystem::newInputDevices() const {
  return new AltoIInputDevices();
}

std::string AltoISystem::promFolder() const {
  return "AltoI";
}
