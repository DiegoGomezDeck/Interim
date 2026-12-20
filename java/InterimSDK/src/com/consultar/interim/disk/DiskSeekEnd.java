package com.consultar.interim.disk;

import com.consultar.interim.timing.ScheduledEvent;

public class DiskSeekEnd extends ScheduledEvent {

   private DiskController _controller;
   private DiskUnit       _unit;

   public DiskSeekEnd() {
      super();
      _controller = null;
      _unit       = DiskUnit.DP0;
   }

   public final void connect(DiskController controller, DiskUnit unit) {
      _controller = controller;
      _unit       = unit;
   }

   @Override
   public void fire(long skew) {
      _controller.endSeek(_unit);
   }

}
