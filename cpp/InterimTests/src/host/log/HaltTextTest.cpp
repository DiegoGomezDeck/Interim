#include "doctest.h"

#include "log/HaltText.hpp"


TEST_CASE("HaltText says which Alto halted, when and why") {
  CHECK(HaltText::of("101: Bravo", "the microcode jumped to 0", 1234567) == "101: Bravo halted at cycle 1234567: the microcode jumped to 0");
}
