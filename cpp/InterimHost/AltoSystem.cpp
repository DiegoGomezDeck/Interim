#include "AltoSystem.hpp"


int AltoSystem::proms() const {
  return microcodePROMs().proms() + CONSTANT_PROMS;
}

std::string AltoSystem::prom(int index) const {
  if (index < microcodePROMs().proms()) {
    return microcodePROMs().prom(index);
  }
  return constantPROMs().prom(index - microcodePROMs().proms());
}
