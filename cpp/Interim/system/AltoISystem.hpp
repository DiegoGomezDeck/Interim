#ifndef AltoISystem_hpp
#define AltoISystem_hpp

#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/AltoIMicrocodePROMs.hpp"
#include "system/AltoISystemType.hpp"
#include "system/AltoSystem.hpp"


class AltoISystem : public AltoSystem {
private:
  const AltoIMicrocodePROMs _microcodePROMs;
  const AltoIConstantPROMs  _constantPROMs;
  const AltoISystemType     _systemType;

public:
  const MicrocodePROMs& microcodePROMs() const;

  const ConstantPROMs& constantPROMs() const;

  const SystemType& systemType() const;

  MainMemory* newMainMemory(IOArea* ioArea) const;

  InputDevices* newInputDevices() const;

  std::string promFolder() const;

};


#endif
