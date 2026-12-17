#include "doctest.h"

#include "cpu/SpecialFunction2.hpp"


TEST_CASE("SpecialFunction2 codes are the standard F2 values of manual 2.1 and appendix A") {
  CHECK((int) SpecialFunction2::NONE              == 0);
  CHECK((int) SpecialFunction2::BUS_EQUALS_ZERO   == 1);
  CHECK((int) SpecialFunction2::SH_LESS_THAN_ZERO == 2);
  CHECK((int) SpecialFunction2::SH_EQUALS_ZERO    == 3);
  CHECK((int) SpecialFunction2::BUS               == 4);
  CHECK((int) SpecialFunction2::ALUCY             == 5);
  CHECK((int) SpecialFunction2::LOAD_MD           == 6);
  CHECK((int) SpecialFunction2::CONSTANT          == 7);
}

TEST_CASE("SpecialFunction2 names the eight task-specific F2 codes, 10B to 17B, so that any 4-bit F2 is a SpecialFunction2") {
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_10 == 010);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_11 == 011);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_12 == 012);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_13 == 013);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_14 == 014);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_15 == 015);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_16 == 016);
  CHECK((int) SpecialFunction2::TASK_SPECIFIC_17 == 017);
}
