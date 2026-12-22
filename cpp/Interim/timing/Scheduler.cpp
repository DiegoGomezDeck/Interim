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

void Scheduler::postponeAll(long long delay) {
  for (ScheduledEvent* waiting = _first; waiting != NULL; waiting = waiting->next()) {
    waiting->setTime(waiting->time() + delay);
  }
}

void Scheduler::saveTo(SnapshotWriter* writer, const ScheduledEvents* events) const {
  writer->writeLong("now", _now);
  writer->writeInt("waiting", waitingCount());
  writer->openSection("events");
  saveWaitingTo(writer);
  saveIdleTo(writer, events);
  writer->closeSection();
}

void Scheduler::saveWaitingTo(SnapshotWriter* writer) const {
  int turn = 0;
  for (const ScheduledEvent* waiting = _first; waiting != NULL; waiting = waiting->next()) {
    if (waiting->name().empty()) {
      throw std::logic_error("a scheduled event waiting has no name");
    }
    writer->openSection(waiting->name());
    writer->writeInt("turn", turn);
    writer->writeLong("time", waiting->time());
    writer->closeSection();
    turn++;
  }
}

void Scheduler::saveIdleTo(SnapshotWriter* writer, const ScheduledEvents* events) const {
  for (int index = 0; index < events->count(); index++) {
    if (!isWaiting(events->at(index))) {
      writer->openSection(events->at(index)->name());
      writer->writeInt("turn", NO_TURN);
      writer->closeSection();
    }
  }
}

void Scheduler::restoreFrom(SnapshotReader* reader, const ScheduledEvents* events) {
  const long long now = reader->readLong("now", _now);
  postponeAll(now - _now);
  _now = now;
  const int waiting = reader->readInt("waiting", 0);
  reader->openSection("events");
  removeSaved(reader, events);
  for (int turn = waiting - 1; turn >= 0; turn--) {
    restoreTurn(turn, reader, events);
  }
  reader->closeSection();
}

void Scheduler::removeSaved(const SnapshotReader* reader, const ScheduledEvents* events) {
  for (int index = 0; index < events->count(); index++) {
    ScheduledEvent* const event = events->at(index);
    if (isWaiting(event) && reader->has(event->name())) {
      remove(event);
    }
  }
}

void Scheduler::restoreTurn(int turn, SnapshotReader* reader, const ScheduledEvents* events) {
  for (int index = 0; index < events->count(); index++) {
    ScheduledEvent* const event = events->at(index);
    reader->openSection(event->name());
    if (reader->readInt("turn", NO_TURN) == turn) {
      event->setTime(reader->readLong("time", _now));
      insert(event);
    }
    reader->closeSection();
  }
}
