#include "doctest.h"

#include "fakes/AltoKeyListenerSpy.hpp"
#include "panels/AltoKeyTouches.hpp"

#include <vector>


static const AltoKeyboardLayout LAYOUT(PageRect(0, 0, 680, 204));
static const PagePoint          ON_ESC(60, 20);
static const PagePoint          ON_A(125, 100);
static const PagePoint          ON_LEFT_SHIFT(80, 140);
static const PagePoint          ON_SPACE(340, 180);
static const PagePoint          ON_ABORT(600, 180);
static const PagePoint          ON_SWAT(610, 140);
static const PagePoint          BETWEEN_KEYS(80, 20);
static const uintptr_t          FIRST_FINGER  = 1;
static const uintptr_t          SECOND_FINGER = 2;
static const uintptr_t          THIRD_FINGER  = 3;

using Events = std::vector<AltoKeyEvent>;

TEST_CASE("AltoKeyTouches holds the key a finger touches until the finger lifts") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_ESC, LAYOUT);
  CHECK(listener.events() == Events{ AltoKeyEvent::down(AltoKey::ESC) });
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{ AltoKeyEvent::down(AltoKey::ESC), AltoKeyEvent::up(AltoKey::ESC) });
}

TEST_CASE("AltoKeyTouches holds each key its own finger touches, so shift and a letter are held together") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_LEFT_SHIFT, LAYOUT);
  touches.began(SECOND_FINGER, ON_A, LAYOUT);
  touches.ended(SECOND_FINGER);
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{
    AltoKeyEvent::down(AltoKey::SHIFT_LEFT), AltoKeyEvent::down(AltoKey::A),
    AltoKeyEvent::up(AltoKey::A), AltoKeyEvent::up(AltoKey::SHIFT_LEFT)
  });
}

TEST_CASE("AltoKeyTouches holds several keys at once, each until its own finger lifts") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_ESC, LAYOUT);
  touches.began(SECOND_FINGER, ON_A, LAYOUT);
  touches.began(THIRD_FINGER, ON_SPACE, LAYOUT);
  touches.ended(SECOND_FINGER);
  CHECK(touches.isHeld(AltoKey::ESC));
  CHECK_FALSE(touches.isHeld(AltoKey::A));
  CHECK(touches.isHeld(AltoKey::SPACE));
}

TEST_CASE("AltoKeyTouches releases a key two fingers hold only when the last of them lifts") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_SPACE, LAYOUT);
  touches.began(SECOND_FINGER, ON_SPACE, LAYOUT);
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{ AltoKeyEvent::down(AltoKey::SPACE) });
  touches.ended(SECOND_FINGER);
  CHECK(listener.events() == Events{ AltoKeyEvent::down(AltoKey::SPACE), AltoKeyEvent::up(AltoKey::SPACE) });
}

TEST_CASE("AltoKeyTouches holds nothing for a finger between the keys, nor for one it does not know") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, BETWEEN_KEYS, LAYOUT);
  touches.ended(FIRST_FINGER);
  touches.ended(SECOND_FINGER);
  CHECK(listener.events().empty());
}

TEST_CASE("AltoKeyTouches holds left shift and SWAT together while a finger holds Abort, and releases both when it lifts") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_ABORT, LAYOUT);
  CHECK(touches.isHeld(AltoKey::SHIFT_LEFT));
  CHECK(touches.isHeld(AltoKey::BLANK_BOTTOM));
  touches.ended(FIRST_FINGER);
  CHECK(listener.events() == Events{
    AltoKeyEvent::down(AltoKey::SHIFT_LEFT), AltoKeyEvent::down(AltoKey::BLANK_BOTTOM),
    AltoKeyEvent::up(AltoKey::BLANK_BOTTOM), AltoKeyEvent::up(AltoKey::SHIFT_LEFT)
  });
}

TEST_CASE("AltoKeyTouches leaves held the left shift another finger holds when Abort lifts") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  touches.began(FIRST_FINGER, ON_LEFT_SHIFT, LAYOUT);
  touches.began(SECOND_FINGER, ON_ABORT, LAYOUT);
  touches.ended(SECOND_FINGER);
  CHECK(touches.isHeld(AltoKey::SHIFT_LEFT));
  CHECK(listener.events() == Events{
    AltoKeyEvent::down(AltoKey::SHIFT_LEFT), AltoKeyEvent::down(AltoKey::BLANK_BOTTOM), AltoKeyEvent::up(AltoKey::BLANK_BOTTOM)
  });
}

TEST_CASE("AltoKeyTouches tells that Abort is held while left shift and SWAT both are, whichever fingers hold them") {
  AltoKeyListenerSpy listener;
  AltoKeyTouches     touches(&listener);
  CHECK_FALSE(touches.isAbortHeld());
  touches.began(FIRST_FINGER, ON_ABORT, LAYOUT);
  CHECK(touches.isAbortHeld());
  touches.ended(FIRST_FINGER);
  touches.began(SECOND_FINGER, ON_LEFT_SHIFT, LAYOUT);
  CHECK_FALSE(touches.isAbortHeld());
  touches.began(THIRD_FINGER, ON_SWAT, LAYOUT);
  CHECK(touches.isAbortHeld());
}
