#include "SystemName.hpp"

#include "AltoIIXMSystem.hpp"

#include <stdexcept>


static const AltoIIXMSystem ALTO_II_XM;

const AltoSystem& SystemName::named(const std::string& name) {
  if (name == "Alto II XM") {
    return ALTO_II_XM;
  }
  throw std::invalid_argument("no " + name + ": it is Alto II XM");
}
