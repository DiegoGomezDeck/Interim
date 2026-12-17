#include "doctest.h"

#include "input/MouseButton.hpp"


TEST_CASE("MouseButton numbers RED, BLUE and YELLOW from 0, in the order of their UTILIN bits 13 to 15") {
  CHECK((int) MouseButton::RED    == 0);
  CHECK((int) MouseButton::BLUE   == 1);
  CHECK((int) MouseButton::YELLOW == 2);
}
