package com.consultar.interim.ethernet;

import com.consultar.interim.timing.ScheduledEvent;

public class PacketWordArrival extends ScheduledEvent {

   private PacketTransceiver _transceiver;

   public PacketWordArrival() {
      super();
      _transceiver = null;
   }

   public final void connect(PacketTransceiver transceiver) {
      _transceiver = transceiver;
   }

   @Override
   public void fire(long skew) {
      _transceiver.wordArrived();
   }

}
