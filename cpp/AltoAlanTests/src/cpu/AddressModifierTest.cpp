#include "doctest.h"

#include "cpu/AddressModifier.hpp"
#include "cpu/SpecialFunction2.hpp"


static const int            NOTHING     = 0;
static const int            ONE         = 1;
static const unsigned short ZERO        = 0;
static const unsigned short ANY_SHIFTER = 0012345;
static const bool           ANY_ALUC0   = true;

TEST_CASE("AddressModifier BUS=0 ORs 1 onto NEXT when the BUS is 0, and nothing otherwise") {
  const unsigned short  nonZero  = 0000400;
  const AddressModifier modifier = AddressModifier();
  CHECK(modifier.modify(SpecialFunction2::BUS_EQUALS_ZERO, ZERO, ANY_SHIFTER, ANY_ALUC0) == ONE);
  CHECK(modifier.modify(SpecialFunction2::BUS_EQUALS_ZERO, nonZero, ANY_SHIFTER, ANY_ALUC0) == NOTHING);
}

TEST_CASE("AddressModifier SH=0 ORs 1 onto NEXT when the SHIFTER OUTPUT is 0, and nothing otherwise") {
  const unsigned short  anyBus   = 0177777;
  const unsigned short  nonZero  = 0000001;
  const AddressModifier modifier = AddressModifier();
  CHECK(modifier.modify(SpecialFunction2::SH_EQUALS_ZERO, anyBus, ZERO, ANY_ALUC0) == ONE);
  CHECK(modifier.modify(SpecialFunction2::SH_EQUALS_ZERO, anyBus, nonZero, ANY_ALUC0) == NOTHING);
}

TEST_CASE("AddressModifier BUS ORs BUS[6-15], the low 10 bits of the BUS, onto NEXT") {
  const unsigned short  bus      = 0177405;
  const int             bus6To15 = 01405;
  const AddressModifier modifier = AddressModifier();
  CHECK(modifier.modify(SpecialFunction2::BUS, bus, ANY_SHIFTER, ANY_ALUC0) == bus6To15);
}

TEST_CASE("AddressModifier ALUCY ORs ALUC0 onto NEXT") {
  const unsigned short  anyBus   = 0177777;
  const AddressModifier modifier = AddressModifier();
  CHECK(modifier.modify(SpecialFunction2::ALUCY, anyBus, ANY_SHIFTER, true) == ONE);
  CHECK(modifier.modify(SpecialFunction2::ALUCY, anyBus, ANY_SHIFTER, false) == NOTHING);
}
