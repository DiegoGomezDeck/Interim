#include "AltoIIXMSystem.hpp"

#include "memory/XMMainMemory.hpp"


const MicrocodePROMs& AltoIIXMSystem::microcodePROMs() const {
  return _microcodePROMs;
}

const ConstantPROMs& AltoIIXMSystem::constantPROMs() const {
  return _constantPROMs;
}

const DispatchPROMChip& AltoIIXMSystem::dispatchPROMChip() const {
  return _dispatchPROMChip;
}

const SystemType& AltoIIXMSystem::systemType() const {
  return _systemType;
}

MainMemory* AltoIIXMSystem::newMainMemory(IOArea* ioArea) const {
  return new XMMainMemory(ioArea);
}

InputDevices* AltoIIXMSystem::newInputDevices() const {
  return new InputDevices();
}

std::string AltoIIXMSystem::promFolder() const {
  return "AltoII";
}
