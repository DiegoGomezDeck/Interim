#include "ScheduledEvent.hpp"

#include <stddef.h>


ScheduledEvent::ScheduledEvent() :
  _time(0),
  _next(NULL)
{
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
