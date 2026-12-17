#include "doctest.h"

#include "cpu/ALUFunction.hpp"


TEST_CASE("ALUFunction codes are the ALUF values of manual 2.1 and appendix A, in octal") {
  CHECK((int) ALUFunction::BUS                 == 0);
  CHECK((int) ALUFunction::T                   == 1);
  CHECK((int) ALUFunction::BUS_OR_T            == 2);
  CHECK((int) ALUFunction::BUS_AND_T           == 3);
  CHECK((int) ALUFunction::BUS_XOR_T           == 4);
  CHECK((int) ALUFunction::BUS_PLUS_1          == 5);
  CHECK((int) ALUFunction::BUS_MINUS_1         == 6);
  CHECK((int) ALUFunction::BUS_PLUS_T          == 7);
  CHECK((int) ALUFunction::BUS_MINUS_T         == 010);
  CHECK((int) ALUFunction::BUS_MINUS_T_MINUS_1 == 011);
  CHECK((int) ALUFunction::BUS_PLUS_T_PLUS_1   == 012);
  CHECK((int) ALUFunction::BUS_PLUS_SKIP       == 013);
  CHECK((int) ALUFunction::BUS_DOT_T           == 014);
  CHECK((int) ALUFunction::BUS_AND_NOT_T       == 015);
}

TEST_CASE("ALUFunction names the two codes the manual leaves undefined, 16B and 17B, so that any 4-bit ALUF is an ALUFunction") {
  CHECK((int) ALUFunction::UNDEFINED_16 == 016);
  CHECK((int) ALUFunction::UNDEFINED_17 == 017);
}
