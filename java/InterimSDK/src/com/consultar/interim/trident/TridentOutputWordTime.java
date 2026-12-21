package com.consultar.interim.trident;

import com.consultar.interim.timing.ScheduledEvent;

public class TridentOutputWordTime extends ScheduledEvent {

   private TridentController _controller;

   public TridentOutputWordTime() {
      super();
      _controller = null;
   }

   public final void connect(TridentController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.outputWordTime(skew);
   }

}
