package com.consultar.interim.timing;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class Scheduler implements CycleClock {

   private static final int NO_TURN = -1;

   private long            _now;
   private ScheduledEvent  _first;
   private ScheduledEvents _events;

   private void insert(ScheduledEvent event) {
      event.setWaiting(true);
      if (_first == null || _first.time() >= event.time()) {
         event.setNext(_first);
         _first = event;
         return;
      }
      ScheduledEvent previous = _first;
      while (previous.next() != null && previous.next().time() < event.time()) {
         previous = previous.next();
      }
      event.setNext(previous.next());
      previous.setNext(event);
   }

   private void remove(ScheduledEvent event) {
      if (_first == event) {
         _first = event.next();
      }
      else {
         ScheduledEvent previous = _first;
         while (previous.next() != event) {
            previous = previous.next();
         }
         previous.setNext(event.next());
      }
      event.setNext(null);
      event.setWaiting(false);
   }

   private boolean isDue(ScheduledEvent event) {
      return event != null && _now >= event.time();
   }

   private int waitingCount() {
      int count = 0;
      for (ScheduledEvent waiting = _first; waiting != null; waiting = waiting.next()) {
         count++;
      }
      return count;
   }

   private void postponeAll(long delay) {
      for (ScheduledEvent waiting = _first; waiting != null; waiting = waiting.next()) {
         waiting.setTime(waiting.time() + delay);
      }
   }

   private void saveWaitingTo(SnapshotWriter writer) {
      int turn = 0;
      for (ScheduledEvent waiting = _first; waiting != null; waiting = waiting.next()) {
         if (waiting.name().isEmpty()) {
            throw new RuntimeException("a scheduled event waiting has no name");
         }
         writer.openSection(waiting.name());
         writer.writeInt("turn", turn);
         writer.writeLong("time", waiting.time());
         writer.closeSection();
         turn++;
      }
   }

   private void saveIdleTo(SnapshotWriter writer) {
      for (int index = 0; index < _events.count(); index++) {
         if (!isWaiting(_events.at(index))) {
            writer.openSection(_events.at(index).name());
            writer.writeInt("turn", Scheduler.NO_TURN);
            writer.closeSection();
         }
      }
   }

   private void removeSaved(SnapshotReader reader) {
      for (int index = 0; index < _events.count(); index++) {
         final ScheduledEvent event = _events.at(index);
         if (isWaiting(event) && reader.has(event.name())) {
            remove(event);
         }
      }
   }

   private void restoreTurn(int turn, SnapshotReader reader) {
      for (int index = 0; index < _events.count(); index++) {
         final ScheduledEvent event = _events.at(index);
         reader.openSection(event.name());
         if (reader.readInt("turn", Scheduler.NO_TURN) == turn) {
            event.setTime(reader.readLong("time", _now));
            insert(event);
         }
         reader.closeSection();
      }
   }

   public Scheduler() {
      _now    = 0;
      _first  = null;
      _events = new ScheduledEvents();
   }

   public final void add(final String name, ScheduledEvent event) {
      _events.add(name, event);
   }

   public final void schedule(ScheduledEvent event, long delay) {
      if (isWaiting(event)) {
         throw new RuntimeException("event already scheduled");
      }
      event.setTime(_now + delay);
      insert(event);
   }

   public final void reschedule(ScheduledEvent event, long delay) {
      if (isWaiting(event)) {
         remove(event);
      }
      schedule(event, delay);
   }

   public final void postpone(ScheduledEvent event, long delay) {
      if (isWaiting(event)) {
         remove(event);
         event.setTime(event.time() + delay);
         insert(event);
      }
   }

   public final boolean isWaiting(ScheduledEvent event) {
      return event.isWaiting();
   }

   public final void cycle() {
      _now += AltoTiming.NOMINAL_CYCLE_NANOSECONDS;
      while (isDue(_first)) {
         final ScheduledEvent due = _first;
         _first = due.next();
         due.setNext(null);
         due.setWaiting(false);
         due.fire(_now - due.time());
      }
   }

   @Override
   public long cycles() {
      return AltoTiming.cyclesIn(_now);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeLong("now", _now);
      writer.writeInt("waiting", waitingCount());
      writer.openSection("events");
      saveWaitingTo(writer);
      saveIdleTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      final long now = reader.readLong("now", _now);
      postponeAll(now - _now);
      _now = now;
      final int waiting = reader.readInt("waiting", 0);
      reader.openSection("events");
      removeSaved(reader);
      for (int turn = waiting - 1; turn >= 0; turn--) {
         restoreTurn(turn, reader);
      }
      reader.closeSection();
   }

   public void dispose() {
   }

}
