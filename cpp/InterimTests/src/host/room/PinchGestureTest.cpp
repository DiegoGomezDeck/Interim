#include "room/PinchGesture.hpp"

#include "doctest.h"


TEST_CASE("PinchGesture turns apart once the fingers are clearly farther than they began, and together once they are clearly nearer") {
  PinchGesture gesture;
  gesture.began();
  CHECK(gesture.changed(1.1) == PinchTurn::NONE);
  CHECK(gesture.changed(1.2) == PinchTurn::APART);
  gesture.began();
  CHECK(gesture.changed(0.9) == PinchTurn::NONE);
  CHECK(gesture.changed(0.8) == PinchTurn::TOGETHER);
}

TEST_CASE("PinchGesture turns only once until the fingers begin again, however far they go") {
  PinchGesture gesture;
  gesture.began();
  CHECK(gesture.changed(1.3) == PinchTurn::APART);
  CHECK(gesture.changed(3) == PinchTurn::NONE);
  CHECK(gesture.changed(0.2) == PinchTurn::NONE);
  gesture.began();
  CHECK(gesture.changed(1.3) == PinchTurn::APART);
}
