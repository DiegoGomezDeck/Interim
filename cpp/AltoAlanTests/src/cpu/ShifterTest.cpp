#include "doctest.h"

#include "cpu/Shifter.hpp"
#include "cpu/SpecialFunction1.hpp"


TEST_CASE("Shifter passes L through when F1 is not a shift") {
  const unsigned short l = 0x8421;
  CHECK(Shifter().shift(SpecialFunction1::NONE, l) == l);
}

TEST_CASE("Shifter L LSH 1 shifts L left one bit, dropping bit 15 and bringing in a 0") {
  const unsigned short l       = 0x8421;
  const unsigned short shifted = 0x0842;
  CHECK(Shifter().shift(SpecialFunction1::L_LSH_1, l) == shifted);
}

TEST_CASE("Shifter L RSH 1 shifts L right one bit, dropping bit 0 and bringing in a 0") {
  const unsigned short l       = 0x8421;
  const unsigned short shifted = 0x4210;
  CHECK(Shifter().shift(SpecialFunction1::L_RSH_1, l) == shifted);
}

TEST_CASE("Shifter L LCY 8 cycles L left eight bits, swapping its bytes") {
  const unsigned short l       = 0x8421;
  const unsigned short swapped = 0x2184;
  CHECK(Shifter().shift(SpecialFunction1::L_LCY_8, l) == swapped);
}
