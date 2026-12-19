#include "doctest.h"

#include "cpu/PROMNibbles.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <stdexcept>


TEST_CASE("PROMNibbles accepts a PROM image that holds the nibbles its kind of PROM holds") {
  const int      constantNibbles = 256;
  PROMImagesFake proms;
  proms.erase("C0", constantNibbles);
  CHECK_NOTHROW(PROMNibbles::require(&proms, "C0", constantNibbles, "constant"));
}

TEST_CASE("PROMNibbles refuses a PROM image that holds other than the nibbles its kind of PROM holds, saying the kind and the count") {
  const int      microcodeNibbles = 1024;
  PROMImagesFake proms;
  proms.erase("U55", microcodeNibbles - 1);
  CHECK_THROWS_WITH_AS(PROMNibbles::require(&proms, "U55", microcodeNibbles, "microcode"), "a microcode PROM holds 1024 nibbles", std::logic_error);
}
