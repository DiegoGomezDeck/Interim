package com.consultar.altoalan.disk;

import com.consultar.altoalan.timing.ScheduledEvent;

public class DiskSectorPulse extends ScheduledEvent {

   private DiskController _controller;

   public DiskSectorPulse() {
      super();
      _controller = null;
   }

   public final void connect(DiskController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.sectorPulse(skew);
   }

}
