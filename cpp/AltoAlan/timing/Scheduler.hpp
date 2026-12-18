#ifndef Scheduler_hpp
#define Scheduler_hpp

#include "timing/CycleClock.hpp"
#include "timing/ScheduledEvent.hpp"


class Scheduler : public CycleClock {
public:
  static const long long CYCLE_NANOSECONDS = 170;

private:
  long long       _now;
  ScheduledEvent* _first;

  bool isWaiting(const ScheduledEvent* event) const;

  void insert(ScheduledEvent* event);

  void remove(ScheduledEvent* event);

  bool isDue(const ScheduledEvent* event) const;

public:
  Scheduler();

  void schedule(ScheduledEvent* event, long long delay);

  void reschedule(ScheduledEvent* event, long long delay);

  void cycle();

  long long cycles() const;

};


#endif
