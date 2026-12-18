#ifndef AltoSystem_hpp
#define AltoSystem_hpp

#include "cpu/ConstantPROMs.hpp"
#include "cpu/MicrocodePROMs.hpp"
#include "cpu/SystemType.hpp"
#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"

#include <string>
#include <vector>


class AltoSystem {
private:
  static const int CONSTANT_PROMS = 4;

public:
  virtual ~AltoSystem() {
  }

  virtual const MicrocodePROMs& microcodePROMs() const = 0;

  virtual const ConstantPROMs& constantPROMs() const = 0;

  virtual const SystemType& systemType() const = 0;

  virtual MainMemory* newMainMemory(IOArea* ioArea) const = 0;

  virtual std::string promFolder() const = 0;

  std::vector<std::string> promNames() const;

};


#endif
