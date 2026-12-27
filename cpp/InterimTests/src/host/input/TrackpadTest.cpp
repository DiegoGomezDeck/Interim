#include "doctest.h"

#include "fakes/TrackpadListenerSpy.hpp"
#include "input/Trackpad.hpp"
#include "panels/PagePoint.hpp"

#include <string>
#include <vector>


static const int       FINGER        = 1;
static const int       SECOND_FINGER = 2;
static const int       THIRD_FINGER  = 3;
static const double    BEGAN         = 1000;
static const double    SOON          = BEGAN + 50;
static const double    LATE          = BEGAN + Trackpad::TAP_MILLIS + 1;
static const double    LATER         = LATE + Trackpad::TAP_MILLIS + 1;
static const PagePoint PLACE(100, 200);
static const PagePoint BESIDE(160, 190);
static const PagePoint BEYOND_A_TAP(100 + Trackpad::TAP_REACH, 200);

using Events = std::vector<std::string>;

TEST_CASE("Trackpad tells a tap when a finger lifts soon from where it touched") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  CHECK(listener.events().empty());
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped with 1" });
}

TEST_CASE("Trackpad keeps the mouse still while a tap's finger trembles, so the tap lands where the cursor is") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.moved(FINGER, PagePoint(103, 198), SOON);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped with 1" });
}

TEST_CASE("Trackpad moves the mouse as far as a dragged finger goes once it is beyond a tap's reach, wherever it touched, and tells no tap") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.moved(FINGER, BEYOND_A_TAP, SOON);
  trackpad.moved(FINGER, PagePoint(BEYOND_A_TAP.x() + 5, 197), SOON);
  trackpad.moved(FINGER, PagePoint(BEYOND_A_TAP.x() + 3, 197), SOON);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "moved 5 -3", "moved -2 0" });
}

TEST_CASE("Trackpad moves the mouse with the smallest drag of a finger that has rested longer than a tap") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.moved(FINGER, PLACE, LATE);
  trackpad.moved(FINGER, PagePoint(101, 200), LATE);
  CHECK(listener.events() == Events{ "moved 1 0" });
}

TEST_CASE("Trackpad tells no tap when a finger lifts after resting longer than a tap") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.ended(FINGER, LATE);
  CHECK(listener.events().empty());
}

TEST_CASE("Trackpad carries the fractions of a point from one move to the next, so a slow drag loses none") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.moved(FINGER, PLACE, LATE);
  trackpad.moved(FINGER, PagePoint(100.75, 199.25), LATE);
  trackpad.moved(FINGER, PagePoint(101.5, 198.5), LATE);
  trackpad.moved(FINGER, PagePoint(102, 198), LATE);
  CHECK(listener.events() == Events{ "moved 1 -1", "moved 1 -1" });
}

TEST_CASE("Trackpad follows the last finger to touch, with no jump to it, and leaves the others alone") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.began(SECOND_FINGER, PagePoint(400, 400), LATE);
  trackpad.moved(FINGER, PagePoint(300, 300), LATE);
  trackpad.moved(SECOND_FINGER, PagePoint(400, 400), LATER);
  trackpad.moved(SECOND_FINGER, PagePoint(402, 400), LATER);
  trackpad.ended(FINGER, LATER);
  CHECK(listener.events() == Events{ "moved 2 0" });
}

TEST_CASE("Trackpad tells no tap for a touch the system cancels, and moves with it no more") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.cancelled(FINGER);
  trackpad.moved(FINGER, BEYOND_A_TAP, LATE);
  trackpad.moved(FINGER, PLACE, LATE);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events().empty());
}

TEST_CASE("Trackpad tells a tap of two or three fingers once, with how many they were, when the last of them lifts") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.began(SECOND_FINGER, BESIDE, SOON);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events().empty());
  trackpad.ended(SECOND_FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped with 2" });
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.began(SECOND_FINGER, BESIDE, BEGAN);
  trackpad.began(THIRD_FINGER, PLACE, SOON);
  trackpad.ended(THIRD_FINGER, SOON);
  trackpad.ended(SECOND_FINGER, SOON);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped with 2", "tapped with 3" });
}

TEST_CASE("Trackpad tells the two taps of a quick double tap, each when its finger lifts") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped with 1" });
  trackpad.began(SECOND_FINGER, PLACE, SOON);
  trackpad.ended(SECOND_FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped with 1", "tapped with 1" });
}

TEST_CASE("Trackpad neither taps nor moves the mouse with two fingers when one of them goes beyond a tap's reach") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.began(SECOND_FINGER, PLACE, BEGAN);
  trackpad.moved(FINGER, BEYOND_A_TAP, SOON);
  trackpad.moved(SECOND_FINGER, BEYOND_A_TAP, SOON);
  trackpad.moved(SECOND_FINGER, PLACE, SOON);
  trackpad.ended(FINGER, SOON);
  trackpad.ended(SECOND_FINGER, SOON);
  CHECK(listener.events().empty());
}

TEST_CASE("Trackpad tells no tap of two fingers when the system cancels one of them") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.began(SECOND_FINGER, BESIDE, BEGAN);
  trackpad.cancelled(FINGER);
  trackpad.ended(SECOND_FINGER, SOON);
  CHECK(listener.events().empty());
}

TEST_CASE("Trackpad forgets a finger whose lift it never saw when another touches later") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.began(SECOND_FINGER, PLACE, LATE);
  trackpad.ended(SECOND_FINGER, LATE);
  CHECK(listener.events() == Events{ "tapped with 1" });
}
