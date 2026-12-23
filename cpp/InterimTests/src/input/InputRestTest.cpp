#include "doctest.h"

#include "input/InputRest.hpp"


TEST_CASE("InputRest is known from when it is remembered until input arrives") {
  InputRest rest;
  CHECK_FALSE(rest.isKnown());
  rest.remember();
  CHECK(rest.isKnown());
  rest.inputArrived();
  CHECK_FALSE(rest.isKnown());
}
