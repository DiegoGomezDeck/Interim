package com.consultar.interim.dover;

import com.consultar.interim.timing.ScheduledEvent;

public class ROSLineSync extends ScheduledEvent {

   private TTLROSAdapter _adapter;

   public ROSLineSync() {
      super();
      _adapter = null;
   }

   public final void connect(TTLROSAdapter adapter) {
      _adapter = adapter;
   }

   @Override
   public void fire(long skew) {
      _adapter.lineSync();
   }

}
