#include "AltoSystem.hpp"

#include "cpu/ConstantROM.hpp"


int AltoSystem::proms() const {
  return microcodePROMs().proms() + ConstantROM::PROMS;
}

std::string AltoSystem::prom(int index) const {
  if (index < microcodePROMs().proms()) {
    return microcodePROMs().prom(index);
  }
  return constantPROMs().prom(index - microcodePROMs().proms());
}
