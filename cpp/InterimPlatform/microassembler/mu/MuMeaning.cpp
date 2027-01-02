#include "MuMeaning.hpp"

#include <set>


static const std::set<MuSymbolType> CLAUSES = {MuSymbolType::F1, MuSymbolType::F2, MuSymbolType::F3};

static const std::set<MuSymbolType> DESTINATIONS = {
  MuSymbolType::R_DESTINATION,
  MuSymbolType::F1_DESTINATION,
  MuSymbolType::F2_DESTINATION,
  MuSymbolType::F2_R_DESTINATION,
  MuSymbolType::F3_DESTINATION,
  MuSymbolType::L_DESTINATION,
  MuSymbolType::T_DESTINATION,
  MuSymbolType::XMAR_DESTINATION
};

static const std::set<MuSymbolType> SOURCES = {
  MuSymbolType::R_SOURCE,
  MuSymbolType::CONSTANT,
  MuSymbolType::MASK_CONSTANT,
  MuSymbolType::BUS_SOURCE,
  MuSymbolType::F1_SHIFT,
  MuSymbolType::MAGIC_SHIFT,
  MuSymbolType::F1_BUS_SOURCE,
  MuSymbolType::F2_BUS_SOURCE,
  MuSymbolType::F2_R_SOURCE,
  MuSymbolType::F3_SOURCE,
  MuSymbolType::L_SOURCE,
  MuSymbolType::T_SOURCE,
  MuSymbolType::ALUF
};

MuMeaning::MuMeaning(MuSymbolType type, int value) :
  _type(type),
  _value(value)
{
}

MuMeaning::MuMeaning(int word) :
  MuMeaning((MuSymbolType) (word >> VALUE_BITS), word & VALUE_MASK)
{
}

MuSymbolType MuMeaning::type() const {
  return _type;
}

int MuMeaning::value() const {
  return _value;
}

bool MuMeaning::isClause() const {
  return CLAUSES.count(_type) != 0;
}

bool MuMeaning::isDestination() const {
  return DESTINATIONS.count(_type) != 0;
}

bool MuMeaning::isSource() const {
  return SOURCES.count(_type) != 0;
}
