#include "doctest.h"

#include "SharedMath.hpp"

#include <cmath>


TEST_CASE("SharedMath rounds to the nearest whole number, and a half away from zero, as C's round") {
  CHECK(SharedMath::round(2.4)  == 2);
  CHECK(SharedMath::round(2.5)  == 3);
  CHECK(SharedMath::round(-2.4) == -2);
  CHECK(SharedMath::round(-2.5) == -3);
  CHECK(SharedMath::round(-0.5) == -1);
  CHECK(SharedMath::round(0)    == 0);
}

TEST_CASE("SharedMath rounds down the greatest number below a half, where adding a half would round it up") {
  CHECK(SharedMath::round(0.49999999999999994)  == 0);
  CHECK(SharedMath::round(-0.49999999999999994) == 0);
}

TEST_CASE("SharedMath leaves a whole number too large to have decimals as it is") {
  const double large = 4503599627370497.0;
  CHECK(SharedMath::round(large)  == large);
  CHECK(SharedMath::round(-large) == -large);
}

TEST_CASE("SharedMath rounds as C's round in steps of an eighth from -100 to 100") {
  for (int eighths = -800; eighths <= 800; eighths++) {
    const double value = eighths / 8.0;
    CHECK(SharedMath::round(value) == std::round(value));
  }
}

TEST_CASE("SharedMath rounds to an int as it rounds to a double") {
  CHECK(SharedMath::roundToInt(99.5)  == 100);
  CHECK(SharedMath::roundToInt(-99.5) == -100);
  CHECK(SharedMath::roundToInt(0.4)   == 0);
}
