#include "Scheduler.hpp"

#include "timing/AltoTiming.hpp"

#include <stddef.h>
#include <stdexcept>


Scheduler::Scheduler() :
  _now(0),
  _first(NULL)
{
}

void Scheduler::schedule(ScheduledEvent* event, long long delay) {
  if (isWaiting(event)) {
    throw std::logic_error("event already scheduled");
  }
  event->setTime(_now + delay);
  insert(event);
}

void Scheduler::reschedule(ScheduledEvent* event, long long delay) {
  if (isWaiting(event)) {
    remove(event);
  }
  schedule(event, delay);
}

void Scheduler::postpone(ScheduledEvent* event, long long delay) {
  if (isWaiting(event)) {
    remove(event);
    event->setTime(event->time() + delay);
    insert(event);
  }
}

bool Scheduler::isWaiting(const ScheduledEvent* event) const {
  for (const ScheduledEvent* waiting = _first; waiting != NULL; waiting = waiting->next()) {
    if (waiting == event) {
      return true;
    }
  }
  return false;
}

void Scheduler::insert(ScheduledEvent* event) {
  if (_first == NULL || _first->time() >= event->time()) {
    event->setNext(_first);
    _first = event;
    return;
  }
  ScheduledEvent* previous = _first;
  while (previous->next() != NULL && previous->next()->time() < event->time()) {
    previous = previous->next();
  }
  event->setNext(previous->next());
  previous->setNext(event);
}

void Scheduler::remove(ScheduledEvent* event) {
  if (_first == event) {
    _first = event->next();
  } else {
    ScheduledEvent* previous = _first;
    while (previous->next() != event) {
      previous = previous->next();
    }
    previous->setNext(event->next());
  }
  event->setNext(NULL);
}

void Scheduler::cycle() {
  _now += AltoTiming::CYCLE_NANOSECONDS;
  while (isDue(_first)) {
    ScheduledEvent* const due = _first;
    _first = due->next();
    due->setNext(NULL);
    due->fire(_now - due->time());
  }
}

long long Scheduler::cycles() const {
  return AltoTiming::cyclesIn(_now);
}

bool Scheduler::isDue(const ScheduledEvent* event) const {
  return event != NULL && _now >= event->time();
}

int Scheduler::waitingCount() const {
  int count = 0;
  for (const ScheduledEvent* waiting = _first; waiting != NULL; waiting = waiting->next()) {
    count++;
  }
  return count;
}

void Scheduler::removeAll() {
  while (_first != NULL) {
    remove(_first);
  }
}

void Scheduler::saveTo(SnapshotWriter* writer, const ScheduledEvents* events) const {
  writer->writeLong(_now);
  writer->writeInt(waitingCount());
  for (const ScheduledEvent* waiting = _first; waiting != NULL; waiting = waiting->next()) {
    writer->writeInt(events->indexOf(waiting));
    writer->writeLong(waiting->time());
  }
}

void Scheduler::restoreFrom(SnapshotReader* reader, const ScheduledEvents* events) {
  removeAll();
  _now = reader->readLong();
  const int       count = reader->readInt();
  ScheduledEvent* last  = NULL;
  for (int waiting = 0; waiting < count; waiting++) {
    ScheduledEvent* const event = events->at(reader->readInt());
    event->setTime(reader->readLong());
    if (last == NULL) {
      _first = event;
    } else {
      last->setNext(event);
    }
    last = event;
  }
}
