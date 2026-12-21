package com.consultar.interim.timing;

public class ScheduledEvents {

   private static final int CAPACITY = 48;

   private ScheduledEvent[] _events = new ScheduledEvent[48];
   private int              _count;

   public ScheduledEvents() {
      _count = 0;
      for (int index = 0; index < ScheduledEvents.CAPACITY; index++) {
         _events[index] = null;
      }
   }

   public final void add(ScheduledEvent event) {
      if (_count == ScheduledEvents.CAPACITY) {
         throw new RuntimeException("too many scheduled events");
      }
      _events[_count] = event;
      _count++;
   }

   public final int indexOf(ScheduledEvent event) {
      for (int index = 0; index < _count; index++) {
         if (_events[index] == event) {
            return index;
         }
      }
      throw new RuntimeException("the event is not one of the scheduled events");
   }

   public final ScheduledEvent at(int index) {
      if (index < 0 || index >= _count) {
         throw new RuntimeException("no scheduled event has that number");
      }
      return _events[index];
   }

   public void dispose() {
   }

}
