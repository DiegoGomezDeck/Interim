package com.consultar.interim.timing;

public abstract class ScheduledEvent {

   private String         _name;
   private long           _time;
   private ScheduledEvent _next;
   private boolean        _waiting;

   public ScheduledEvent() {
      _name    = "";
      _time    = 0;
      _next    = null;
      _waiting = false;
   }

   public void dispose() {
   }

   public final String name() {
      return _name;
   }

   public final void setName(final String name) {
      _name = name;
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

   public final boolean isWaiting() {
      return _waiting;
   }

   public final void setWaiting(boolean waiting) {
      _waiting = waiting;
   }

   public abstract void fire(long skew);

}
