#include "doctest.h"

#include "fakes/TrackpadListenerSpy.hpp"
#include "input/Trackpad.hpp"
#include "panels/PagePoint.hpp"

#include <string>
#include <vector>


static const int       FINGER        = 1;
static const int       SECOND_FINGER = 2;
static const double    BEGAN         = 1000;
static const double    SOON          = BEGAN + 50;
static const double    LATE          = BEGAN + Trackpad::TAP_MILLIS + 1;
static const PagePoint PLACE(100, 200);
static const PagePoint BEYOND_A_TAP(100 + Trackpad::TAP_REACH, 200);

using Events = std::vector<std::string>;

TEST_CASE("Trackpad tells a tap when a finger lifts soon from where it touched") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  CHECK(listener.events().empty());
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped" });
}

TEST_CASE("Trackpad keeps the mouse still while a tap's finger trembles, so the tap lands where the cursor is") {
  TrackpadListenerSpy listener;
  Trackpad            trackpad(&listener);
  trackpad.began(FINGER, PLACE, BEGAN);
  trackpad.moved(FINGER, PagePoint(103, 198), SOON);
  trackpad.ended(FINGER, SOON);
  CHECK(listener.events() == Events{ "tapped" });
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
  trackpad.began(SECOND_FINGER, PagePoint(400, 400), BEGAN);
  trackpad.moved(FINGER, PagePoint(300, 300), LATE);
  trackpad.moved(SECOND_FINGER, PagePoint(400, 400), LATE);
  trackpad.moved(SECOND_FINGER, PagePoint(402, 400), LATE);
  trackpad.ended(FINGER, SOON);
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
