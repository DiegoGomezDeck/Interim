#include "AddressModifier.hpp"

#include "words/Word16.hpp"


const Word16Field AddressModifier::BUS_6_TO_15 = Word16Field(0, 10);

int AddressModifier::modify(SpecialFunction2 f2, unsigned short bus, unsigned short shifterOutput, bool aluc0) const {
  switch (f2) {
    case SpecialFunction2::BUS_EQUALS_ZERO:
      return Word16::bitOf(bus == 0);
    case SpecialFunction2::SH_LESS_THAN_ZERO:
      return Word16::bitOf(Word16::isNegative(shifterOutput));
    case SpecialFunction2::SH_EQUALS_ZERO:
      return Word16::bitOf(shifterOutput == 0);
    case SpecialFunction2::BUS:
      return BUS_6_TO_15.extractFrom(bus);
    case SpecialFunction2::ALUCY:
      return Word16::bitOf(aluc0);
    default:
      return NONE;
  }
}
