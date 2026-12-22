#ifndef Scheduler_hpp
#define Scheduler_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/CycleClock.hpp"
#include "timing/ScheduledEvent.hpp"
#include "timing/ScheduledEvents.hpp"


class Scheduler : public CycleClock {
private:
  static const int NO_TURN = -1;

  long long       _now;
  ScheduledEvent* _first;

  void insert(ScheduledEvent* event);

  void remove(ScheduledEvent* event);

  bool isDue(const ScheduledEvent* event) const;

  int waitingCount() const;

  void postponeAll(long long delay);

  void saveWaitingTo(SnapshotWriter* writer) const;

  void saveIdleTo(SnapshotWriter* writer, const ScheduledEvents* events) const;

  void removeSaved(const SnapshotReader* reader, const ScheduledEvents* events);

  void restoreTurn(int turn, SnapshotReader* reader, const ScheduledEvents* events);

public:
  Scheduler();

  void schedule(ScheduledEvent* event, long long delay);

  void reschedule(ScheduledEvent* event, long long delay);

  void postpone(ScheduledEvent* event, long long delay);

  bool isWaiting(const ScheduledEvent* event) const;

  void cycle();

  long long cycles() const;

  void saveTo(SnapshotWriter* writer, const ScheduledEvents* events) const;

  void restoreFrom(SnapshotReader* reader, const ScheduledEvents* events);

};


#endif
