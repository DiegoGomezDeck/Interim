#include "doctest.h"

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/ScheduledEvent.hpp"
#include "timing/Scheduler.hpp"

#include <memory>
#include <stdexcept>
#include <string>


class ScheduledEventFake : public ScheduledEvent {
private:
  int       _fired;
  long long _skew;
  int*      _firings;
  int       _firing;

public:
  ScheduledEventFake() :
  _fired(0),
  _skew(-1),
  _firings(NULL),
  _firing(-1)
  {
  }

  explicit ScheduledEventFake(int* firings) :
  _fired(0),
  _skew(-1),
  _firings(firings),
  _firing(-1)
  {
  }

  int firing() const {
    return _firing;
  }

  int fired() const {
    return _fired;
  }

  long long skew() const {
    return _skew;
  }

  void fire(long long skew) override {
    _fired++;
    _skew = skew;
    if (_firings != NULL) {
      _firing = (*_firings)++;
    }
  }
};

class ChainedEventFake : public ScheduledEvent {
private:
  Scheduler* const      _scheduler;
  ScheduledEvent* const _chained;
  const long long       _delay;

public:
  ChainedEventFake(Scheduler* scheduler, ScheduledEvent* chained, long long delay) :
  _scheduler(scheduler),
  _chained(chained),
  _delay(delay)
  {
  }

  void fire(long long skew) override {
    _scheduler->schedule(_chained, _delay);
  }
};

class WaitingEventFake : public ScheduledEvent {
private:
  bool _waitedWhenFired;

public:
  WaitingEventFake() :
  _waitedWhenFired(true)
  {
  }

  bool waitedWhenFired() const {
    return _waitedWhenFired;
  }

  void fire(long long skew) override {
    _waitedWhenFired = isWaiting();
  }
};

TEST_CASE("Scheduler fires an event due now at the end of the next cycle, 170 ns later, with that skew (ContrAlto's 170 ns time step)") {
  const long long    now       = 0;
  const long long    cycleTime = 170;
  Scheduler          scheduler;
  ScheduledEventFake event;
  scheduler.schedule(&event, now);
  CHECK(event.fired() == 0);
  scheduler.cycle();
  CHECK(event.fired() == 1);
  CHECK(event.skew() == cycleTime);
}

TEST_CASE("Scheduler fires an event in the first cycle that reaches its time, with the time elapsed since then as skew") {
  const long long    wordTime    = 9606;
  const int          cyclesEarly = 56;
  const long long    skew        = 57 * 170 - wordTime;
  Scheduler          scheduler;
  ScheduledEventFake event;
  scheduler.schedule(&event, wordTime);
  for (int cycle = 0; cycle < cyclesEarly; cycle++) {
    scheduler.cycle();
  }
  CHECK(event.fired() == 0);
  scheduler.cycle();
  CHECK(event.fired() == 1);
  CHECK(event.skew() == skew);
}

TEST_CASE("Scheduler keeps several events, and fires each in its time") {
  const long long    early = 170;
  const long long    late  = 340;
  Scheduler          scheduler;
  ScheduledEventFake earlyEvent;
  ScheduledEventFake lateEvent;
  scheduler.schedule(&lateEvent, late);
  scheduler.schedule(&earlyEvent, early);
  scheduler.cycle();
  CHECK(earlyEvent.fired() == 1);
  CHECK(lateEvent.fired() == 0);
  scheduler.cycle();
  CHECK(earlyEvent.fired() == 1);
  CHECK(lateEvent.fired() == 1);
}

TEST_CASE("Scheduler fires events due at the same time newest first, as ContrAlto's queue puts a new event before the first one not earlier") {
  const long long    time    = 170;
  int                firings = 0;
  Scheduler          scheduler;
  ScheduledEventFake older(&firings);
  ScheduledEventFake newer(&firings);
  ScheduledEventFake earliest(&firings);
  scheduler.schedule(&earliest, 0);
  scheduler.schedule(&older, time);
  scheduler.schedule(&newer, time);
  scheduler.cycle();
  CHECK(earliest.firing() == 0);
  CHECK(newer.firing()    == 1);
  CHECK(older.firing()    == 2);
}

TEST_CASE("Scheduler fires in the same cycle an event that a firing event schedules already due, as ContrAlto's word time starts the next sector pulse") {
  const long long    now = 0;
  Scheduler          scheduler;
  ScheduledEventFake chained;
  ChainedEventFake   event(&scheduler, &chained, now);
  scheduler.schedule(&event, now);
  scheduler.cycle();
  CHECK(chained.fired() == 1);
}

TEST_CASE("Scheduler refuses to schedule an event already waiting to fire") {
  const long long    later = 340;
  Scheduler          scheduler;
  ScheduledEventFake event;
  scheduler.schedule(&event, later);
  CHECK_THROWS_AS(scheduler.schedule(&event, later), std::logic_error);
}

TEST_CASE("ScheduledEvent waits from the time it is scheduled until it fires, and no longer while it fires, so it can schedule itself again") {
  const long long  twoCycles = 340;
  Scheduler        scheduler;
  WaitingEventFake event;
  CHECK(!event.isWaiting());
  scheduler.schedule(&event, twoCycles);
  CHECK(event.isWaiting());
  scheduler.cycle();
  CHECK(event.isWaiting());
  scheduler.cycle();
  CHECK(!event.isWaiting());
  CHECK(!event.waitedWhenFired());
}

TEST_CASE("Scheduler reschedules an event waiting to fire: it fires once, at its new time, as ContrAlto's event scheduled again before it fires") {
  const long long    early = 170;
  const long long    late  = 510;
  Scheduler          scheduler;
  ScheduledEventFake event;
  ScheduledEventFake earlier;
  scheduler.schedule(&event, early);
  scheduler.schedule(&earlier, 0);
  scheduler.reschedule(&event, late);
  scheduler.cycle();
  CHECK(earlier.fired() == 1);
  scheduler.cycle();
  CHECK(event.fired() == 0);
  scheduler.cycle();
  CHECK(event.fired() == 1);
  scheduler.cycle();
  CHECK(event.fired() == 1);
}

TEST_CASE("Scheduler reschedules an event not waiting to fire as it schedules it") {
  const long long    time = 170;
  Scheduler          scheduler;
  ScheduledEventFake event;
  scheduler.reschedule(&event, time);
  scheduler.cycle();
  CHECK(event.fired() == 1);
}

TEST_CASE("Scheduler postpones an event waiting to fire by the delay given, and leaves an event not waiting as it is") {
  const long long    time  = 170;
  const long long    delay = 340;
  Scheduler          scheduler;
  ScheduledEventFake event;
  ScheduledEventFake idle;
  scheduler.schedule(&event, time);
  scheduler.postpone(&event, delay);
  scheduler.postpone(&idle, delay);
  scheduler.cycle();
  scheduler.cycle();
  CHECK(event.fired() == 0);
  scheduler.cycle();
  CHECK(event.fired() == 1);
  scheduler.cycle();
  CHECK(event.fired() == 1);
  CHECK(idle.fired() == 0);
}

TEST_CASE("Scheduler counts the cycles elapsed since power-on: during the first cycle it is 0, after three it is 3") {
  Scheduler scheduler;
  CHECK(scheduler.cycles() == 0);
  scheduler.cycle();
  scheduler.cycle();
  scheduler.cycle();
  CHECK(scheduler.cycles() == 3);
}

class SchedulerRig {
private:
  int _firings;

public:
  ScheduledEventFake carry;
  ScheduledEventFake strobon;
  ScheduledEventFake stskena;
  Scheduler          scheduler;

  SchedulerRig() :
  _firings(0),
  carry(&_firings),
  strobon(&_firings),
  stskena(&_firings)
  {
  }

  int firings() const {
    return _firings;
  }

  void saveTo(SnapshotWriter* writer) const {
    scheduler.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    scheduler.restoreFrom(reader);
  }
};

TEST_CASE("Scheduler restored from a snapshot has its time and the events waiting, each at its time, the ones due at the same time in their order, and no other, wherever each event is registered") {
  const long long later  = 340;
  const long long sooner = 170;
  SchedulerRig    saved;
  SchedulerRig    restored;
  saved.scheduler.add("carry", &saved.carry);
  saved.scheduler.add("STROBON", &saved.strobon);
  saved.scheduler.add("STSKENA", &saved.stskena);
  restored.scheduler.add("STSKENA", &restored.stskena);
  restored.scheduler.add("STROBON", &restored.strobon);
  restored.scheduler.add("carry", &restored.carry);
  saved.scheduler.schedule(&saved.carry, later);
  saved.scheduler.schedule(&saved.strobon, later);
  saved.scheduler.cycle();
  restored.scheduler.schedule(&restored.stskena, sooner);
  restored.scheduler.schedule(&restored.strobon, sooner);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.scheduler.cycles() == 1);
  restored.scheduler.cycle();
  CHECK(restored.strobon.firing() == 0);
  CHECK(restored.carry.firing() == 1);
  CHECK(restored.carry.skew() == 0);
  CHECK(restored.stskena.fired() == 0);
  CHECK(saved.firings() == 0);
  CHECK_NOTHROW(restored.scheduler.schedule(&restored.stskena, sooner));
}

TEST_CASE("Scheduler restored from a snapshot that never heard of an event keeps that event waiting as long as it had to, from the time of the snapshot, and one not waiting idle") {
  const long long delay = 340;
  SchedulerRig    saved;
  SchedulerRig    restored;
  saved.scheduler.add("carry", &saved.carry);
  restored.scheduler.add("carry", &restored.carry);
  restored.scheduler.add("STROBON", &restored.strobon);
  restored.scheduler.add("STSKENA", &restored.stskena);
  saved.scheduler.cycle();
  saved.scheduler.cycle();
  saved.scheduler.cycle();
  saved.scheduler.schedule(&saved.carry, delay);
  restored.scheduler.schedule(&restored.strobon, delay);
  SnapshotCopy::restore(saved, &restored);
  CHECK(restored.scheduler.cycles() == 3);
  CHECK_FALSE(restored.scheduler.isWaiting(&restored.stskena));
  restored.scheduler.cycle();
  CHECK(restored.firings() == 0);
  restored.scheduler.cycle();
  CHECK(restored.carry.firing() == 0);
  CHECK(restored.strobon.firing() == 1);
  CHECK(restored.strobon.skew() == 0);
}

TEST_CASE("Scheduler restored from a snapshot ignores an event it does not know, and keeps the order of the others due at the same time") {
  const long long delay = 170;
  SchedulerRig    saved;
  SchedulerRig    restored;
  saved.scheduler.add("carry", &saved.carry);
  saved.scheduler.add("STROBON", &saved.strobon);
  saved.scheduler.add("STSKENA", &saved.stskena);
  restored.scheduler.add("carry", &restored.carry);
  restored.scheduler.add("STSKENA", &restored.stskena);
  saved.scheduler.schedule(&saved.carry, delay);
  saved.scheduler.schedule(&saved.strobon, delay);
  saved.scheduler.schedule(&saved.stskena, delay);
  SnapshotCopy::restore(saved, &restored);
  restored.scheduler.cycle();
  CHECK(restored.stskena.firing() == 0);
  CHECK(restored.carry.firing() == 1);
  CHECK(restored.strobon.fired() == 0);
}

TEST_CASE("Scheduler refuses to save an event waiting that was not registered, as it has no name") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotWriter                  writer(snapshot.get());
  SchedulerRig                    saved;
  saved.scheduler.schedule(&saved.carry, 170);
  CHECK_THROWS_WITH_AS(saved.saveTo(&writer), "a scheduled event waiting has no name", std::logic_error);
}

TEST_CASE("Scheduler refuses a second event of the same name, as a snapshot tells events apart by their names") {
  SchedulerRig rig;
  rig.scheduler.add("STSKENA", &rig.stskena);
  CHECK_THROWS_WITH_AS(rig.scheduler.add("STSKENA", &rig.strobon), "two scheduled events are named STSKENA", std::logic_error);
}
