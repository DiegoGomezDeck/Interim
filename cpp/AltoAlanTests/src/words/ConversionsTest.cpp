#include "doctest.h"

#include "words/Conversions.hpp"


TEST_CASE("Conversions makes an unsigned int with the same 32 bits as an int, two's complement for negative values") {
  CHECK(Conversions::toUnsignedInt(013)        == 013u);
  CHECK(Conversions::toUnsignedInt(0x7FFFFFFF) == 0x7FFFFFFFu);
  CHECK(Conversions::toUnsignedInt(-1)         == 0xFFFFFFFFu);
}
