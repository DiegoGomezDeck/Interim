#include "AltoSystem.hpp"


std::vector<std::string> AltoSystem::promNames() const {
  std::vector<std::string> names;
  for (int prom = 0; prom < microcodePROMs().proms(); prom++) {
    names.push_back(microcodePROMs().prom(prom));
  }
  for (int prom = 0; prom < CONSTANT_PROMS; prom++) {
    names.push_back(constantPROMs().prom(prom));
  }
  return names;
}
