#include "ScheduledEvent.hpp"

#include <stddef.h>


ScheduledEvent::ScheduledEvent() :
  _name(""),
  _time(0),
  _next(NULL)
{
}

const std::string& ScheduledEvent::name() const {
  return _name;
}

void ScheduledEvent::setName(const std::string& name) {
  _name = name;
}

long long ScheduledEvent::time() const {
  return _time;
}

void ScheduledEvent::setTime(long long time) {
  _time = time;
}

ScheduledEvent* ScheduledEvent::next() const {
  return _next;
}

void ScheduledEvent::setNext(ScheduledEvent* next) {
  _next = next;
}
