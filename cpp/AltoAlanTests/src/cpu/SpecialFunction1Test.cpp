#include "doctest.h"

#include "cpu/SpecialFunction1.hpp"


TEST_CASE("SpecialFunction1 codes are the standard F1 values of manual 2.1 and appendix A") {
  CHECK((int) SpecialFunction1::NONE     == 0);
  CHECK((int) SpecialFunction1::LOAD_MAR == 1);
  CHECK((int) SpecialFunction1::TASK     == 2);
  CHECK((int) SpecialFunction1::BLOCK    == 3);
  CHECK((int) SpecialFunction1::L_LSH_1  == 4);
  CHECK((int) SpecialFunction1::L_RSH_1  == 5);
  CHECK((int) SpecialFunction1::L_LCY_8  == 6);
  CHECK((int) SpecialFunction1::CONSTANT == 7);
}

TEST_CASE("SpecialFunction1 names the eight task-specific F1 codes, 10B to 17B, so that any 4-bit F1 is a SpecialFunction1") {
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_10 == 010);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_11 == 011);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_12 == 012);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_13 == 013);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_14 == 014);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_15 == 015);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_16 == 016);
  CHECK((int) SpecialFunction1::TASK_SPECIFIC_17 == 017);
}
