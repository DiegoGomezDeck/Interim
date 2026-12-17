package com.consultar.altoalan.timing;

public abstract class ScheduledEvent {

   private long           _time;
   private ScheduledEvent _next;

   public ScheduledEvent() {
      _time = 0;
      _next = null;
   }

   public void dispose() {
   }

   public final long time() {
      return _time;
   }

   public final void setTime(long time) {
      _time = time;
   }

   public final ScheduledEvent next() {
      return _next;
   }

   public final void setNext(ScheduledEvent next) {
      _next = next;
   }

   public abstract void fire(long skew);

}
