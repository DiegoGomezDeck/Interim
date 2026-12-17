#include "doctest.h"

#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"


TEST_CASE("RAMRelatedFunctions names the RAM-related F1s SWMODE, WRTRAM and RDRAM with their codes of appendix A") {
  CHECK((int) RAMRelatedFunctions::SWMODE == 010);
  CHECK((int) RAMRelatedFunctions::WRTRAM == 011);
  CHECK((int) RAMRelatedFunctions::RDRAM  == 012);
}

TEST_CASE("RAMRelatedFunctions tells the RAM-related F1s from the other F1s") {
  const int functions = 020;
  for (int f1 = 0; f1 < functions; f1++) {
    const bool ramRelated = f1 == 010 || f1 == 011 || f1 == 012;
    CHECK(RAMRelatedFunctions::isRAMRelated((SpecialFunction1) f1) == ramRelated);
  }
}
