#include "doctest.h"

#include "timing/ScheduledEvent.hpp"
#include "timing/ScheduledEvents.hpp"

#include <stdexcept>


class NumberedEventFake : public ScheduledEvent {
public:
  void fire(long long) override {
  }
};

TEST_CASE("ScheduledEvents numbers the events added to it from 0, in the order they were added, and finds each by its number") {
  NumberedEventFake first;
  NumberedEventFake second;
  ScheduledEvents   events;
  events.add(&first);
  events.add(&second);
  CHECK(events.indexOf(&first) == 0);
  CHECK(events.indexOf(&second) == 1);
  CHECK(events.at(0) == &first);
  CHECK(events.at(1) == &second);
}

TEST_CASE("ScheduledEvents refuses the number of an event not added to it, and a number it did not give") {
  NumberedEventFake added;
  NumberedEventFake other;
  ScheduledEvents   events;
  events.add(&added);
  CHECK_THROWS_AS(events.indexOf(&other), std::logic_error);
  CHECK_THROWS_AS(events.at(1), std::logic_error);
  CHECK_THROWS_AS(events.at(-1), std::logic_error);
}

TEST_CASE("ScheduledEvents holds 48 events, more than the 37 an Alto schedules (display 11, disk 10, Ethernet 3, Trident 3 and a seek end for each of its 8 drives, the Orbit's refresh timer and the Dover's line sync), and refuses a 49th") {
  const int         capacity = 48;
  NumberedEventFake events[capacity + 1];
  ScheduledEvents   roster;
  for (int index = 0; index < capacity; index++) {
    roster.add(&events[index]);
  }
  CHECK(roster.at(capacity - 1) == &events[capacity - 1]);
  CHECK_THROWS_AS(roster.add(&events[capacity]), std::logic_error);
}
