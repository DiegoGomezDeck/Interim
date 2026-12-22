#include "doctest.h"

#include "CheckConcurrency.hpp"


TEST_CASE("CheckConcurrency runs as many checks at a time as INTERIM_CONCURRENT_CHECKS says, whatever the cores") {
  CHECK(CheckConcurrency::of("12", 4) == 12);
  CHECK(CheckConcurrency::of("1", 16) == 1);
}

TEST_CASE("CheckConcurrency runs one check a core when INTERIM_CONCURRENT_CHECKS is not set, or is not a number of checks, as two a core run some out of time where the cores are many") {
  CHECK(CheckConcurrency::of(nullptr, 4) == 4);
  CHECK(CheckConcurrency::of(nullptr, 12) == 12);
  CHECK(CheckConcurrency::of("", 4) == 4);
  CHECK(CheckConcurrency::of("0", 4) == 4);
  CHECK(CheckConcurrency::of("-3", 4) == 4);
  CHECK(CheckConcurrency::of("many", 4) == 4);
}

TEST_CASE("CheckConcurrency runs 4 checks at a time when the number of cores is not known") {
  CHECK(CheckConcurrency::of(nullptr, 0) == 4);
}
