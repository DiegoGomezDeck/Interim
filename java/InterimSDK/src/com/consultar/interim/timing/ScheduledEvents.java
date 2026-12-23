package com.consultar.interim.timing;

import java.util.Objects;

public class ScheduledEvents {

   private static final int CAPACITY = 48;

   private ScheduledEvent[] _events = new ScheduledEvent[48];
   private int              _count;

   private boolean has(final String name) {
      for (int index = 0; index < _count; index++) {
         if (Objects.equals(_events[index].name(), name)) {
            return true;
         }
      }
      return false;
   }

   public ScheduledEvents() {
      _count = 0;
      for (int index = 0; index < ScheduledEvents.CAPACITY; index++) {
         _events[index] = null;
      }
   }

   public final void add(final String name, ScheduledEvent event) {
      if (_count == ScheduledEvents.CAPACITY) {
         throw new RuntimeException("too many scheduled events");
      }
      if (has(name)) {
         throw new RuntimeException("two scheduled events are named " + name);
      }
      event.setName(name);
      _events[_count] = event;
      _count++;
   }

   public final int count() {
      return _count;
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
