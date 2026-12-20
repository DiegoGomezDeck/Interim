package com.consultar.interim.ethernet;

import com.consultar.interim.timing.ScheduledEvent;

public class EthernetWordTransmission extends ScheduledEvent {

   private EthernetController _controller;

   public EthernetWordTransmission() {
      super();
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.transmitWord();
   }

}
