package com.consultar.interim.disk;

import com.consultar.interim.timing.ScheduledEvent;

public class DiskSeclate extends ScheduledEvent {

   private DiskController _controller;

   public DiskSeclate() {
      super();
      _controller = null;
   }

   public final void connect(DiskController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.seclate(skew);
   }

}
