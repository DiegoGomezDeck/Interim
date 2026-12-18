package com.consultar.altoalan.timing;

public class Scheduler implements CycleClock {

   public static final long CYCLE_NANOSECONDS = 170;

   private long           _now;
   private ScheduledEvent _first;

   private boolean isWaiting(ScheduledEvent event) {
      for (ScheduledEvent waiting = _first; waiting != null; waiting = waiting.next()) {
         if (waiting == event) {
            return true;
         }
      }
      return false;
   }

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

   public final void cycle() {
      _now += Scheduler.CYCLE_NANOSECONDS;
      while (isDue(_first)) {
         final ScheduledEvent due = _first;
         _first = due.next();
         due.setNext(null);
         due.fire(_now - due.time());
      }
   }

   @Override
   public long cycles() {
      return _now / Scheduler.CYCLE_NANOSECONDS;
   }

   public void dispose() {
   }

}
