#include "doctest.h"

#include "CheckConcurrency.hpp"


TEST_CASE("CheckConcurrency runs as many checks at a time as INTERIM_CONCURRENT_CHECKS says") {
  CHECK(CheckConcurrency::of("12") == 12);
  CHECK(CheckConcurrency::of("1") == 1);
}

TEST_CASE("CheckConcurrency runs 4 checks at a time when INTERIM_CONCURRENT_CHECKS is not set, or is not a number of checks") {
  CHECK(CheckConcurrency::of(nullptr) == 4);
  CHECK(CheckConcurrency::of("") == 4);
  CHECK(CheckConcurrency::of("0") == 4);
  CHECK(CheckConcurrency::of("-3") == 4);
  CHECK(CheckConcurrency::of("many") == 4);
}
