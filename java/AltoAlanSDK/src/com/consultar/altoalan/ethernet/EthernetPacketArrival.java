package com.consultar.altoalan.ethernet;

public class EthernetPacketArrival implements PacketReceiver {

   private EthernetController _controller;

   public EthernetPacketArrival() {
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void receive(final EthernetPacket packet) {
      _controller.hostPacketReceived(packet);
   }

   public void dispose() {
   }

}
