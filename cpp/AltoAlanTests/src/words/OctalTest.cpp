#include "doctest.h"

#include "words/Octal.hpp"


TEST_CASE("Octal writes a number in octal digits, as the Alto manual and its microcode listings do, without the B suffix") {
  CHECK(Octal::text(0)       == "0");
  CHECK(Octal::text(7)       == "7");
  CHECK(Octal::text(010)     == "10");
  CHECK(Octal::text(01061)   == "1061");
  CHECK(Octal::text(0177777) == "177777");
}
