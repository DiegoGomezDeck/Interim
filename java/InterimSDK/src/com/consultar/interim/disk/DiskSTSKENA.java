package com.consultar.interim.disk;

import com.consultar.interim.timing.ScheduledEvent;

public class DiskSTSKENA extends ScheduledEvent {

   private DiskController _controller;

   public DiskSTSKENA() {
      super();
      _controller = null;
   }

   public final void connect(DiskController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.clockSTSKENA();
   }

}
