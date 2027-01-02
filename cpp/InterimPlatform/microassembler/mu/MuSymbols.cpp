#include "MuSymbols.hpp"

#include "microassembler/MicroText.hpp"
#include "microassembler/mu/MuNumber.hpp"

#include <stdexcept>
#include <vector>


static const size_t WORDS = 3;

MuSymbols::MuSymbols() :
  _symbols(),
  _constants()
{
}

std::string MuSymbols::nameIn(const std::string& declaration) {
  return declaration.substr(1, declaration.find('$', 1) - 1);
}

void MuSymbols::define(const std::string& declaration) {
  const size_t      second = declaration.find('$', 1);
  const std::string name   = nameIn(declaration);
  if (second == std::string::npos || second + 1 == declaration.size() || name.empty()) {
    throw std::invalid_argument("a declaration is $name$definition");
  }
  _symbols.erase(name);
  _symbols.insert({name, symbolOf(declaration.substr(second + 1))});
}

MuSymbol MuSymbols::symbolOf(const std::string& definition) {
  const std::string rest = definition.substr(1);
  switch (definition[0]) {
    case 'L':
      return literal(rest);
    case 'M':
      return mask(rest);
    case 'R':
      return registerOf(rest);
    default:
      return MuSymbol::constantAt(_constants.addressOf(MuNumber::valueOf(definition)), false);
  }
}

MuSymbol MuSymbols::literal(const std::string& words) {
  const std::vector<std::string> parts = MicroText::split(words, ",");
  if (parts.size() != WORDS) {
    throw std::invalid_argument("a symbol has three words");
  }
  return MuSymbol(MuMeaning(MuNumber::valueOf(parts[0])), MuMeaning(MuNumber::valueOf(parts[1])), MuNumber::valueOf(parts[2]));
}

MuSymbol MuSymbols::mask(const std::string& definition) {
  const std::vector<std::string> parts = MicroText::split(definition, ":");
  if (parts.size() != 2) {
    throw std::invalid_argument("a mask constant is $name$Mn:v");
  }
  return MuSymbol::constantAt(_constants.addressOfMask(MuNumber::valueOf(parts[1]), MuNumber::valueOf(parts[0])), true);
}

MuSymbol MuSymbols::registerOf(const std::string& number) {
  const int value = MuNumber::valueOf(number);
  if (value >= REGISTERS) {
    throw std::invalid_argument("no register " + number);
  }
  return MuSymbol::registerNumbered(value);
}

const MuSymbol* MuSymbols::find(const std::string& name) const {
  const std::map<std::string, MuSymbol>::const_iterator found = _symbols.find(name);
  return found == _symbols.end() ? nullptr : &found->second;
}

const MuConstants& MuSymbols::constants() const {
  return _constants;
}
