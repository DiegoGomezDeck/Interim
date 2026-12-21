package com.consultar.interim.timing;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class Scheduler implements CycleClock {

   private long           _now;
   private ScheduledEvent _first;

   private void insert(ScheduledEvent event) {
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

   private void removeAll() {
      while (_first != null) {
         remove(_first);
      }
   }

   public Scheduler() {
      _now   = 0;
      _first = null;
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
      for (ScheduledEvent waiting = _first; waiting != null; waiting = waiting.next()) {
         if (waiting == event) {
            return true;
         }
      }
      return false;
   }

   public final void cycle() {
      _now += AltoTiming.CYCLE_NANOSECONDS;
      while (isDue(_first)) {
         final ScheduledEvent due = _first;
         _first = due.next();
         due.setNext(null);
         due.fire(_now - due.time());
      }
   }

   @Override
   public long cycles() {
      return AltoTiming.cyclesIn(_now);
   }

   public final void saveTo(SnapshotWriter writer, ScheduledEvents events) {
      writer.writeLong(_now);
      writer.writeInt(waitingCount());
      for (ScheduledEvent waiting = _first; waiting != null; waiting = waiting.next()) {
         writer.writeInt(events.indexOf(waiting));
         writer.writeLong(waiting.time());
      }
   }

   public final void restoreFrom(SnapshotReader reader, ScheduledEvents events) {
      removeAll();
      _now = reader.readLong();
      final int      count = reader.readInt();
      ScheduledEvent last  = null;
      for (int waiting = 0; waiting < count; waiting++) {
         final ScheduledEvent event = events.at(reader.readInt());
         event.setTime(reader.readLong());
         if (last == null) {
            _first = event;
         }
         else {
            last.setNext(event);
         }
         last = event;
      }
   }

   public void dispose() {
   }

}
