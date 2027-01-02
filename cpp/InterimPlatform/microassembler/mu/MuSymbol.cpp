#include "MuSymbol.hpp"


static const int FIRST_NEED                     = 13;
static const int FIRST_DEFINITION               = 5;
static const int ALL                            = MuSymbol::L | MuSymbol::BUS | MuSymbol::ALU;
static const int NEEDS_L_AND_DEFINES_THE_BUS    = 060100;
static const int NO_DESTINATION_DEFINES_THE_BUS = 000100;

MuSymbol::MuSymbol(const MuMeaning& meaning, const MuMeaning& asSource, int attributes) :
  _meaning(meaning),
  _asSource(asSource),
  _attributes(attributes)
{
}

MuSymbol MuSymbol::registerNumbered(int number) {
  return MuSymbol(MuMeaning(MuSymbolType::R_DESTINATION, number), MuMeaning(MuSymbolType::R_SOURCE, number), NEEDS_L_AND_DEFINES_THE_BUS);
}

MuSymbol MuSymbol::constantAt(int address, bool isMask) {
  return MuSymbol(MuMeaning(MuSymbolType::ILLEGAL, 0), MuMeaning(isMask ? MuSymbolType::MASK_CONSTANT : MuSymbolType::CONSTANT, address), NO_DESTINATION_DEFINES_THE_BUS);
}

const MuMeaning& MuSymbol::meaning() const {
  return _meaning;
}

const MuMeaning& MuSymbol::asSource() const {
  return _asSource;
}

int MuSymbol::needs() const {
  return ~(_attributes >> FIRST_NEED) & ALL;
}

int MuSymbol::defines() const {
  return _attributes >> FIRST_DEFINITION & ALL;
}

bool MuSymbol::definesALUOfTheBus() const {
  return (_attributes & ALU_OF_THE_BUS) != 0;
}
