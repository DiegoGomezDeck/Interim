#include "doctest.h"

#include "activity/GroupedDigits.hpp"


TEST_CASE("GroupedDigits writes a number under a thousand as it is") {
  CHECK(GroupedDigits::of(0) == "0");
  CHECK(GroupedDigits::of(999) == "999");
}

TEST_CASE("GroupedDigits sets the thousands apart with commas, with every zero of each group") {
  CHECK(GroupedDigits::of(1000) == "1,000");
  CHECK(GroupedDigits::of(37690) == "37,690");
  CHECK(GroupedDigits::of(1234007) == "1,234,007");
}
