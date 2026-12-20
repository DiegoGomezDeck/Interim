#include "doctest.h"

#include "input/MouseButton.hpp"
#include "input/MouseEventButtons.hpp"


static const int  MAIN      = 0;
static const int  AUXILIARY = 1;
static const int  SECONDARY = 2;
static const int  BACK      = 3;
static const int  FORWARD   = 4;
static const bool OPTION    = true;
static const bool NO_OPTION = false;

TEST_CASE("MouseEventButtons presses the browser's MouseEvent.button left, middle and right as RED, YELLOW and BLUE, as ContrAlto 2 does") {
  MouseEventButtons buttons;
  CHECK(buttons.press(MAIN, NO_OPTION) == MouseButton::RED);
  CHECK(buttons.press(AUXILIARY, NO_OPTION) == MouseButton::YELLOW);
  CHECK(buttons.press(SECONDARY, NO_OPTION) == MouseButton::BLUE);
}

TEST_CASE("MouseEventButtons presses an Option+click (Alt+click) of the left button as YELLOW, so a trackpad gives all three Alto buttons") {
  MouseEventButtons buttons;
  CHECK(buttons.press(MAIN, OPTION) == MouseButton::YELLOW);
}

TEST_CASE("MouseEventButtons keeps Option on the left button only: Option with the middle or right button presses YELLOW or BLUE") {
  MouseEventButtons buttons;
  CHECK(buttons.press(AUXILIARY, OPTION) == MouseButton::YELLOW);
  CHECK(buttons.press(SECONDARY, OPTION) == MouseButton::BLUE);
}

TEST_CASE("MouseEventButtons releases the Alto button its press chose, even when Option was let go before the click") {
  MouseEventButtons buttons;
  buttons.press(MAIN, OPTION);
  CHECK(buttons.release(MAIN) == MouseButton::YELLOW);
}

TEST_CASE("MouseEventButtons releases RED for a plain click after an Option+click") {
  MouseEventButtons buttons;
  buttons.press(MAIN, OPTION);
  buttons.release(MAIN);
  buttons.press(MAIN, NO_OPTION);
  CHECK(buttons.release(MAIN) == MouseButton::RED);
}

TEST_CASE("MouseEventButtons releases a button's usual Alto button when its press was not seen, as for a click begun outside the canvas") {
  MouseEventButtons buttons;
  CHECK(buttons.release(MAIN) == MouseButton::RED);
  CHECK(buttons.release(AUXILIARY) == MouseButton::YELLOW);
  CHECK(buttons.release(SECONDARY) == MouseButton::BLUE);
}

TEST_CASE("MouseEventButtons leaves the back and forward buttons to the browser") {
  CHECK(MouseEventButtons::isMouseButton(MAIN));
  CHECK(MouseEventButtons::isMouseButton(SECONDARY));
  CHECK(!MouseEventButtons::isMouseButton(BACK));
  CHECK(!MouseEventButtons::isMouseButton(FORWARD));
}
