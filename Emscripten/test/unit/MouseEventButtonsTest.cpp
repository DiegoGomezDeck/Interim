#include "doctest.h"

#include "MouseEventButtons.hpp"
#include "input/MouseButton.hpp"


static const int MAIN      = 0;
static const int AUXILIARY = 1;
static const int SECONDARY = 2;
static const int BACK      = 3;
static const int FORWARD   = 4;

TEST_CASE("MouseEventButtons maps the browser's MouseEvent.button left, middle and right to RED, YELLOW and BLUE, as ContrAlto 2 does") {
  CHECK(MouseEventButtons::mouseButton(MAIN) == MouseButton::RED);
  CHECK(MouseEventButtons::mouseButton(AUXILIARY) == MouseButton::YELLOW);
  CHECK(MouseEventButtons::mouseButton(SECONDARY) == MouseButton::BLUE);
}

TEST_CASE("MouseEventButtons leaves the back and forward buttons to the browser") {
  CHECK(MouseEventButtons::isMouseButton(MAIN));
  CHECK(MouseEventButtons::isMouseButton(SECONDARY));
  CHECK(!MouseEventButtons::isMouseButton(BACK));
  CHECK(!MouseEventButtons::isMouseButton(FORWARD));
}
