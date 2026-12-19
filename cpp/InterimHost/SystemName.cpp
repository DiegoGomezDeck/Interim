#include "SystemName.hpp"

#include "system/AltoIIXMSystem.hpp"
#include "system/AltoISystem.hpp"

#include <stdexcept>


static const AltoISystem    ALTO_I;
static const AltoIIXMSystem ALTO_II_XM;

const AltoSystem& SystemName::named(const std::string& name) {
  if (name == "Alto I") {
    return ALTO_I;
  }
  if (name == "Alto II XM") {
    return ALTO_II_XM;
  }
  throw std::invalid_argument("no " + name + ": it is Alto I or Alto II XM");
}
