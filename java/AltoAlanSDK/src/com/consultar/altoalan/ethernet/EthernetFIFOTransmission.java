package com.consultar.altoalan.ethernet;

import com.consultar.altoalan.timing.ScheduledEvent;

public class EthernetFIFOTransmission extends ScheduledEvent {

   private EthernetController _controller;

   public EthernetFIFOTransmission() {
      super();
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.fifoTransmitted();
   }

}
