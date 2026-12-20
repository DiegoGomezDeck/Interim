#include "ScheduledEvents.hpp"

#include <stddef.h>
#include <stdexcept>


ScheduledEvents::ScheduledEvents() :
  _count(0)
{
  for (int index = 0; index < CAPACITY; index++) {
    _events[index] = NULL;
  }
}

void ScheduledEvents::add(ScheduledEvent* event) {
  if (_count == CAPACITY) {
    throw std::logic_error("too many scheduled events");
  }
  _events[_count] = event;
  _count++;
}

int ScheduledEvents::indexOf(const ScheduledEvent* event) const {
  for (int index = 0; index < _count; index++) {
    if (_events[index] == event) {
      return index;
    }
  }
  throw std::logic_error("the event is not one of the scheduled events");
}

ScheduledEvent* ScheduledEvents::at(int index) const {
  if (index < 0 || index >= _count) {
    throw std::logic_error("no scheduled event has that number");
  }
  return _events[index];
}
