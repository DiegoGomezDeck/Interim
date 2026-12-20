package com.consultar.interim.ethernet;

import com.consultar.interim.timing.ScheduledEvent;

public class EthernetCarrierSense extends ScheduledEvent {

   private EthernetController _controller;

   public EthernetCarrierSense() {
      super();
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.senseCarrier();
   }

}
