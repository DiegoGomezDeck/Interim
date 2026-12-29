#include "doctest.h"

#include "fakes/ButtonListenerSpy.hpp"
#include "panels/HeldTouches.hpp"

#include <string>
#include <vector>


static const uintptr_t FIRST_FINGER  = 1;
static const uintptr_t SECOND_FINGER = 2;
static const uintptr_t THIRD_FINGER  = 3;

using Events = std::vector<std::string>;

TEST_CASE("HeldTouches holds the button a finger touches until the finger lifts") {
  ButtonListenerSpy listener;
  HeldTouches       touches;
  touches.began(FIRST_FINGER, 2, &listener);
  CHECK(listener.events() == Events{ "2 down" });
  CHECK(touches.isHeld(2));
  touches.ended(FIRST_FINGER, &listener);
  CHECK(listener.events() == Events{ "2 down", "2 up" });
  CHECK_FALSE(touches.isHeld(2));
}

TEST_CASE("HeldTouches holds each button its own finger touches, so several are held at once") {
  ButtonListenerSpy listener;
  HeldTouches       touches;
  touches.began(FIRST_FINGER, 0, &listener);
  touches.began(SECOND_FINGER, 2, &listener);
  touches.began(THIRD_FINGER, 4, &listener);
  CHECK(touches.isHeld(0));
  CHECK(touches.isHeld(2));
  CHECK(touches.isHeld(4));
  touches.ended(SECOND_FINGER, &listener);
  touches.ended(FIRST_FINGER, &listener);
  touches.ended(THIRD_FINGER, &listener);
  CHECK(listener.events() == Events{ "0 down", "2 down", "4 down", "2 up", "0 up", "4 up" });
}

TEST_CASE("HeldTouches releases a button two fingers hold only when the last of them lifts") {
  ButtonListenerSpy listener;
  HeldTouches       touches;
  touches.began(FIRST_FINGER, 4, &listener);
  touches.began(SECOND_FINGER, 4, &listener);
  touches.ended(FIRST_FINGER, &listener);
  CHECK(listener.events() == Events{ "4 down" });
  touches.ended(SECOND_FINGER, &listener);
  CHECK(listener.events() == Events{ "4 down", "4 up" });
}

TEST_CASE("HeldTouches tells nothing when a finger it does not know lifts") {
  ButtonListenerSpy listener;
  HeldTouches       touches;
  touches.ended(FIRST_FINGER, &listener);
  CHECK(listener.events().empty());
}
