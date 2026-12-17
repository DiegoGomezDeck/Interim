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

TEST_CASE("Shifter under DNS rotates the 17 bits of CARRY and L: L LSH 1 brings CARRY into bit 15 and bit 0 into CARRY, L RSH 1 CARRY into bit 0 and bit 15 into CARRY (manual 2.1, 3.1)") {
  const Shifter        shifter;
  const unsigned short l              = 0x8421;
  const unsigned short leftCarryIn    = 0x0843;
  const unsigned short leftNoCarryIn  = 0x0842;
  const unsigned short rightCarryIn   = 0xC210;
  const unsigned short rightNoCarryIn = 0x4210;
  const unsigned short noBit0         = 0x7FFF;
  const unsigned short noBit15        = 0xFFFE;
  CHECK(shifter.rotate(SpecialFunction1::L_LSH_1, l, true)  == leftCarryIn);
  CHECK(shifter.rotate(SpecialFunction1::L_LSH_1, l, false) == leftNoCarryIn);
  CHECK(shifter.rotate(SpecialFunction1::L_RSH_1, l, true)  == rightCarryIn);
  CHECK(shifter.rotate(SpecialFunction1::L_RSH_1, l, false) == rightNoCarryIn);
  CHECK(shifter.rotatedCarry(SpecialFunction1::L_LSH_1, l, false));
  CHECK_FALSE(shifter.rotatedCarry(SpecialFunction1::L_LSH_1, noBit0, true));
  CHECK(shifter.rotatedCarry(SpecialFunction1::L_RSH_1, l, false));
  CHECK_FALSE(shifter.rotatedCarry(SpecialFunction1::L_RSH_1, noBit15, true));
}

TEST_CASE("Shifter under DNS leaves CARRY alone when it swaps with L LCY 8 or does not shift (manual 3.1, ContrAlto 2)") {
  const Shifter        shifter;
  const unsigned short l       = 0x8421;
  const unsigned short swapped = 0x2184;
  CHECK(shifter.rotate(SpecialFunction1::L_LCY_8, l, true) == swapped);
  CHECK(shifter.rotate(SpecialFunction1::NONE, l, true)    == l);
  CHECK(shifter.rotatedCarry(SpecialFunction1::L_LCY_8, l, true));
  CHECK_FALSE(shifter.rotatedCarry(SpecialFunction1::NONE, l, false));
}

TEST_CASE("Shifter under MAGIC fills the vacated bit from T: L LSH 1 brings T[0] into bit 15, L RSH 1 T[15] into bit 0; L LCY 8 and no shift ignore it (manual 2.1, 3.4)") {
  const Shifter        shifter;
  const unsigned short l           = 0x8421;
  const unsigned short tEnds       = 0x8001;
  const unsigned short tMiddle     = 0x7FFE;
  const unsigned short leftWithT   = 0x0843;
  const unsigned short leftNoT     = 0x0842;
  const unsigned short rightWithT  = 0xC210;
  const unsigned short rightNoT    = 0x4210;
  const unsigned short swapped     = 0x2184;
  CHECK(shifter.magic(SpecialFunction1::L_LSH_1, l, tEnds)   == leftWithT);
  CHECK(shifter.magic(SpecialFunction1::L_LSH_1, l, tMiddle) == leftNoT);
  CHECK(shifter.magic(SpecialFunction1::L_RSH_1, l, tEnds)   == rightWithT);
  CHECK(shifter.magic(SpecialFunction1::L_RSH_1, l, tMiddle) == rightNoT);
  CHECK(shifter.magic(SpecialFunction1::L_LCY_8, l, tEnds)   == swapped);
  CHECK(shifter.magic(SpecialFunction1::NONE, l, tEnds)      == l);
}
