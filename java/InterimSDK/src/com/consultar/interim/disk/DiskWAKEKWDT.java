package com.consultar.interim.disk;

import com.consultar.interim.timing.ScheduledEvent;

public class DiskWAKEKWDT extends ScheduledEvent {

   private DiskController _controller;

   public DiskWAKEKWDT() {
      super();
      _controller = null;
   }

   public final void connect(DiskController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.clockWAKEKWDT();
   }

}
