#include "room/WheelPinch.hpp"

#include "doctest.h"


TEST_CASE("WheelPinch adds up the small wheel steps a trackpad sends for a pinch: up spreads, down pinches together") {
  WheelPinch pinch;
  CHECK(pinch.turned(-6, 1000) == PinchTurn::NONE);
  CHECK(pinch.turned(-6, 1016) == PinchTurn::NONE);
  CHECK(pinch.turned(-6, 1032) == PinchTurn::APART);
  WheelPinch together;
  CHECK(together.turned(10, 1000) == PinchTurn::NONE);
  CHECK(together.turned(10, 1016) == PinchTurn::TOGETHER);
}

TEST_CASE("WheelPinch turns once for one pinch, and again only after the trackpad rested") {
  WheelPinch pinch;
  CHECK(pinch.turned(-20, 1000) == PinchTurn::APART);
  CHECK(pinch.turned(-20, 1200) == PinchTurn::NONE);
  CHECK(pinch.turned(-20, 1400) == PinchTurn::NONE);
  CHECK(pinch.turned(-20, 1800) == PinchTurn::APART);
}
