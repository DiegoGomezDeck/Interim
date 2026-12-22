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

void ScheduledEvents::add(const std::string& name, ScheduledEvent* event) {
  if (_count == CAPACITY) {
    throw std::logic_error("too many scheduled events");
  }
  if (has(name)) {
    throw std::logic_error("two scheduled events are named " + name);
  }
  event->setName(name);
  _events[_count] = event;
  _count++;
}

bool ScheduledEvents::has(const std::string& name) const {
  for (int index = 0; index < _count; index++) {
    if (_events[index]->name() == name) {
      return true;
    }
  }
  return false;
}

int ScheduledEvents::count() const {
  return _count;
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
