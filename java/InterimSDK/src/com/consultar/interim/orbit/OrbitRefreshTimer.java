package com.consultar.interim.orbit;

import com.consultar.interim.timing.ScheduledEvent;

public class OrbitRefreshTimer extends ScheduledEvent {

   private OrbitController _controller;

   public OrbitRefreshTimer() {
      super();
      _controller = null;
   }

   public final void connect(OrbitController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.refreshTimer(skew);
   }

}
