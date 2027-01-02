#ifndef MuSymbols_hpp
#define MuSymbols_hpp

#include "microassembler/mu/MuConstants.hpp"
#include "microassembler/mu/MuSymbol.hpp"

#include <map>
#include <string>


class MuSymbols {
private:
  static const int REGISTERS = 0100;

  std::map<std::string, MuSymbol> _symbols;
  MuConstants                     _constants;

  MuSymbol symbolOf(const std::string& definition);

  static MuSymbol literal(const std::string& words);

  MuSymbol mask(const std::string& definition);

  static MuSymbol registerOf(const std::string& number);

public:
  MuSymbols();

  static std::string nameIn(const std::string& declaration);

  void define(const std::string& declaration);

  const MuSymbol* find(const std::string& name) const;

  const MuConstants& constants() const;

};


#endif
