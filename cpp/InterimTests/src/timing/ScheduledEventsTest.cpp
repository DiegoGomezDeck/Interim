#include "doctest.h"

#include "timing/ScheduledEvent.hpp"
#include "timing/ScheduledEvents.hpp"

#include <stdexcept>
#include <string>


class RegisteredEventFake : public ScheduledEvent {
public:
  void fire(long long) override {
  }
};

TEST_CASE("ScheduledEvents holds the events added to it in the order they were added, each with the name it was added under") {
  RegisteredEventFake first;
  RegisteredEventFake second;
  ScheduledEvents     events;
  events.add("disk STSKENA", &first);
  events.add("disk STROBON", &second);
  CHECK(events.count() == 2);
  CHECK(events.at(0) == &first);
  CHECK(events.at(1) == &second);
  CHECK(first.name() == "disk STSKENA");
  CHECK(second.name() == "disk STROBON");
}

TEST_CASE("ScheduledEvents refuses the number of an event it does not hold") {
  RegisteredEventFake added;
  ScheduledEvents     events;
  events.add("disk STSKENA", &added);
  CHECK_THROWS_AS(events.at(1), std::logic_error);
  CHECK_THROWS_AS(events.at(-1), std::logic_error);
}

TEST_CASE("ScheduledEvents refuses a second event of the same name, as a snapshot tells events apart by their names") {
  RegisteredEventFake first;
  RegisteredEventFake second;
  ScheduledEvents     events;
  events.add("disk STSKENA", &first);
  CHECK_THROWS_WITH_AS(events.add("disk STSKENA", &second), "two scheduled events are named disk STSKENA", std::logic_error);
}

TEST_CASE("ScheduledEvents holds 48 events, more than the 37 an Alto schedules (display 11, disk 10, Ethernet 3, Trident 3 and a seek end for each of its 8 drives, the Orbit's refresh timer and the Dover's line sync), and refuses a 49th") {
  const int           capacity = 48;
  RegisteredEventFake events[capacity + 1];
  ScheduledEvents     roster;
  for (int index = 0; index < capacity; index++) {
    roster.add(std::to_string(index), &events[index]);
  }
  CHECK(roster.at(capacity - 1) == &events[capacity - 1]);
  CHECK_THROWS_WITH_AS(roster.add("one more", &events[capacity]), "too many scheduled events", std::logic_error);
}
