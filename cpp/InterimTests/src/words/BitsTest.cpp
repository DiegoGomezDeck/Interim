#include "doctest.h"

#include "words/Bits.hpp"


TEST_CASE("Bits reversed swaps the low width bits end for end, as a PROM wired to its lines in reverse order reads them") {
  CHECK(Bits::reversed(0x1u, 4) == 0x8u);
  CHECK(Bits::reversed(0xDu, 4) == 0xBu);
  CHECK(Bits::reversed(0x01u, 8) == 0x80u);
  CHECK(Bits::reversed(0x80u, 8) == 0x01u);
  CHECK(Bits::reversed(0x0Fu, 8) == 0xF0u);
}

TEST_CASE("Bits reversed ignores the bits above width") {
  CHECK(Bits::reversed(0x31u, 4) == 0x8u);
}
