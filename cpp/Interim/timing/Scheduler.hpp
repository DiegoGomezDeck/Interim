#ifndef Scheduler_hpp
#define Scheduler_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/CycleClock.hpp"
#include "timing/ScheduledEvent.hpp"
#include "timing/ScheduledEvents.hpp"


class Scheduler : public CycleClock {
private:
  long long       _now;
  ScheduledEvent* _first;

  bool isWaiting(const ScheduledEvent* event) const;

  void insert(ScheduledEvent* event);

  void remove(ScheduledEvent* event);

  bool isDue(const ScheduledEvent* event) const;

  int waitingCount() const;

  void removeAll();

public:
  Scheduler();

  void schedule(ScheduledEvent* event, long long delay);

  void reschedule(ScheduledEvent* event, long long delay);

  void postpone(ScheduledEvent* event, long long delay);

  void cycle();

  long long cycles() const;

  void saveTo(SnapshotWriter* writer, const ScheduledEvents* events) const;

  void restoreFrom(SnapshotReader* reader, const ScheduledEvents* events);

};


#endif
