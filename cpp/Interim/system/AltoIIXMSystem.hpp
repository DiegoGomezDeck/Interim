#ifndef AltoIIXMSystem_hpp
#define AltoIIXMSystem_hpp

#include "cpu/AltoIIConstantPROMs.hpp"
#include "cpu/AltoIIMicrocodePROMs.hpp"
#include "cpu/OldDispatchPROMChip.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "system/AltoSystem.hpp"


class AltoIIXMSystem : public AltoSystem {
private:
  const AltoIIMicrocodePROMs _microcodePROMs;
  const AltoIIConstantPROMs  _constantPROMs;
  const OldDispatchPROMChip  _dispatchPROMChip;
  const AltoIIXMSystemType   _systemType;

public:
  const MicrocodePROMs& microcodePROMs() const;

  const ConstantPROMs& constantPROMs() const;

  const DispatchPROMChip& dispatchPROMChip() const;

  const SystemType& systemType() const;

  MainMemory* newMainMemory(IOArea* ioArea) const;

  InputDevices* newInputDevices() const;

  std::string promFolder() const;

};


#endif
