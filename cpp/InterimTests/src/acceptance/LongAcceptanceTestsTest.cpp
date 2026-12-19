#include "doctest.h"

#include "acceptance/LongAcceptanceTests.hpp"

#include <cstdlib>
#include <string>


TEST_SUITE_BEGIN("acceptance");

TEST_CASE("LongAcceptanceTests run only when INTERIM_LONG_TESTS is set, so the everyday suite skips the runs of a billion microcycles") {
  const char* const set    = std::getenv(LongAcceptanceTests::VARIABLE);
  const std::string before = set != nullptr ? set : "";
  unsetenv(LongAcceptanceTests::VARIABLE);
  CHECK_FALSE(LongAcceptanceTests::requested());
  setenv(LongAcceptanceTests::VARIABLE, "1", 1);
  CHECK(LongAcceptanceTests::requested());
  unsetenv(LongAcceptanceTests::VARIABLE);
  if (set != nullptr) {
    setenv(LongAcceptanceTests::VARIABLE, before.c_str(), 1);
  }
}

TEST_SUITE_END();
