#include "BootKeyName.hpp"

#include "BootKeyNames.hpp"

#include <stdexcept>


AltoKey BootKeyName::named(const std::string& name) {
  if (!BootKeyNames::isNamed(name)) {
    throw std::invalid_argument("no " + name + ": it is not a key that a boot reads");
  }
  return (AltoKey) BootKeyNames::indexOf(name);
}
