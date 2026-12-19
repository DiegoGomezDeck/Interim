#include "AltoIIConstantPROMs.hpp"

#include "words/Octal.hpp"


std::string AltoIIConstantPROMs::prom(int index) const {
  return "C" + Octal::text(index);
}

unsigned int AltoIIConstantPROMs::bits(unsigned int dataLines) const {
  return ~dataLines & NIBBLE;
}
