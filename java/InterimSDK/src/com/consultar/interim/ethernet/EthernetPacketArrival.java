package com.consultar.interim.ethernet;

public class EthernetPacketArrival implements PacketReceiver {

   private PacketTransceiver _transceiver;

   public EthernetPacketArrival() {
      _transceiver = null;
   }

   public final void connect(PacketTransceiver transceiver) {
      _transceiver = transceiver;
   }

   @Override
   public void receive(final EthernetPacket packet) {
      _transceiver.packetArrived(packet);
   }

   public void dispose() {
   }

}
