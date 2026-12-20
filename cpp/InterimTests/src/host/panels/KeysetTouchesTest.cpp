#include "doctest.h"

#include "fakes/KeysetListenerSpy.hpp"
#include "panels/KeysetTouches.hpp"

#include <string>
#include <vector>


static const KeysetLayout LAYOUT(PageRect(0, 0, 276, 1000));
static const PagePoint    ON_KEY_0(30, 500);
static const PagePoint    ON_KEY_2(140, 500);
static const PagePoint    ON_KEY_4(250, 500);
static const PagePoint    BETWEEN_KEYS(57, 500);
static const uintptr_t    FIRST_FINGER  = 1;
static const uintptr_t    SECOND_FINGER = 2;
static const uintptr_t    THIRD_FINGER  = 3;

using Events = std::vector<std::string>;

TEST_CASE("KeysetTouches holds the key a finger touches until the finger lifts") {
  KeysetListenerSpy listener;
  KeysetTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_KEY_2, LAYOUT);
  CHECK(listener.events() == Events{ "KEY_2 down" });
  CHECK(touches.isHeld(KeysetKey::KEY_2));
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{ "KEY_2 down", "KEY_2 up" });
  CHECK_FALSE(touches.isHeld(KeysetKey::KEY_2));
}

TEST_CASE("KeysetTouches holds each key its own finger touches, so a chord of several keys is held at once") {
  KeysetListenerSpy listener;
  KeysetTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_KEY_0, LAYOUT);
  touches.began(SECOND_FINGER, ON_KEY_2, LAYOUT);
  touches.began(THIRD_FINGER, ON_KEY_4, LAYOUT);
  CHECK(touches.isHeld(KeysetKey::KEY_0));
  CHECK(touches.isHeld(KeysetKey::KEY_2));
  CHECK(touches.isHeld(KeysetKey::KEY_4));
  touches.ended(SECOND_FINGER);
  touches.ended(FIRST_FINGER);
  touches.ended(THIRD_FINGER);
  CHECK(listener.events() == Events{ "KEY_0 down", "KEY_2 down", "KEY_4 down", "KEY_2 up", "KEY_0 up", "KEY_4 up" });
}

TEST_CASE("KeysetTouches releases a key two fingers hold only when the last of them lifts") {
  KeysetListenerSpy listener;
  KeysetTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_KEY_4, LAYOUT);
  touches.began(SECOND_FINGER, ON_KEY_4, LAYOUT);
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{ "KEY_4 down" });
  touches.ended(SECOND_FINGER);
  CHECK(listener.events() == Events{ "KEY_4 down", "KEY_4 up" });
}

TEST_CASE("KeysetTouches holds nothing for a finger between the keys, nor for one it does not know") {
  KeysetListenerSpy listener;
  KeysetTouches     touches(&listener);
  touches.began(FIRST_FINGER, BETWEEN_KEYS, LAYOUT);
  touches.ended(FIRST_FINGER);
  touches.ended(SECOND_FINGER);
  CHECK(listener.events().empty());
}
