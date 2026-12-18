#include "AltoIConstantPROMs.hpp"

#include "words/Octal.hpp"


std::string AltoIConstantPROMs::prom(int index) const {
  return "C" + Octal::text(index) + "_23.BIN";
}

unsigned int AltoIConstantPROMs::bits(unsigned int dataLines) const {
  return dataLines;
}
