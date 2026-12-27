#include "doctest.h"

#include "input/FingerTap.hpp"
#include "input/MouseButton.hpp"


TEST_CASE("FingerTap clicks RED with one finger, BLUE with two, as the right click of a trackpad, and YELLOW with three") {
  CHECK(FingerTap::buttonOf(1) == MouseButton::RED);
  CHECK(FingerTap::buttonOf(2) == MouseButton::BLUE);
  CHECK(FingerTap::buttonOf(3) == MouseButton::YELLOW);
}

TEST_CASE("FingerTap clicks no button with more fingers than the mouse has buttons") {
  CHECK_FALSE(FingerTap::buttonOf(4).has_value());
}
