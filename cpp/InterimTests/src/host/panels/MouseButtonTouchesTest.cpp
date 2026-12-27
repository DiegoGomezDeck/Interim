#include "doctest.h"

#include "fakes/MouseButtonListenerSpy.hpp"
#include "panels/MouseButtonTouches.hpp"

#include <string>
#include <vector>


static const MouseButtonsLayout LAYOUT(PageRect(0, 0, 176, 1000));
static const PagePoint          ON_RED(10, 500);
static const PagePoint          ON_YELLOW(100, 500);
static const PagePoint          ON_BLUE(160, 500);
static const PagePoint          BETWEEN_BUTTONS(60, 500);
static const uintptr_t          FIRST_FINGER  = 1;
static const uintptr_t          SECOND_FINGER = 2;

using Events = std::vector<std::string>;

TEST_CASE("MouseButtonTouches holds the button a finger touches until the finger lifts") {
  MouseButtonListenerSpy listener;
  MouseButtonTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_RED, LAYOUT);
  CHECK(listener.events() == Events{ "RED down" });
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{ "RED down", "RED up" });
}

TEST_CASE("MouseButtonTouches holds each button its own finger touches, so several are held at once") {
  MouseButtonListenerSpy listener;
  MouseButtonTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_RED, LAYOUT);
  touches.began(SECOND_FINGER, ON_BLUE, LAYOUT);
  touches.ended(FIRST_FINGER);
  touches.ended(SECOND_FINGER);
  CHECK(listener.events() == Events{ "RED down", "BLUE down", "RED up", "BLUE up" });
}

TEST_CASE("MouseButtonTouches releases a button two fingers hold only when the last of them lifts") {
  MouseButtonListenerSpy listener;
  MouseButtonTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_YELLOW, LAYOUT);
  touches.began(SECOND_FINGER, ON_YELLOW, LAYOUT);
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{ "YELLOW down" });
  touches.ended(SECOND_FINGER);
  CHECK(listener.events() == Events{ "YELLOW down", "YELLOW up" });
}

TEST_CASE("MouseButtonTouches holds nothing for a finger off the buttons, nor for one it does not know") {
  MouseButtonListenerSpy listener;
  MouseButtonTouches     touches(&listener);
  touches.began(FIRST_FINGER, BETWEEN_BUTTONS, LAYOUT);
  touches.ended(FIRST_FINGER);
  touches.ended(SECOND_FINGER);
  CHECK(listener.events().empty());
}

TEST_CASE("MouseButtonTouches says which buttons are held, so the panel shows them pressed") {
  MouseButtonListenerSpy listener;
  MouseButtonTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_RED, LAYOUT);
  CHECK(touches.isHeld(MouseButton::RED));
  CHECK_FALSE(touches.isHeld(MouseButton::BLUE));
  touches.ended(FIRST_FINGER);
  CHECK_FALSE(touches.isHeld(MouseButton::RED));
}
