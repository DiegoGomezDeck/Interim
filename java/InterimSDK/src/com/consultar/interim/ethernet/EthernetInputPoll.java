package com.consultar.interim.ethernet;

import com.consultar.interim.timing.ScheduledEvent;

public class EthernetInputPoll extends ScheduledEvent {

   private EthernetController _controller;

   public EthernetInputPoll() {
      super();
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.pollInput(skew);
   }

}
