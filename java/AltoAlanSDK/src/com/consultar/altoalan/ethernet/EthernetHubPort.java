package com.consultar.altoalan.ethernet;

public class EthernetHubPort implements PacketEncapsulation {

   private final EthernetHub _hub;
   private PacketReceiver    _receiver;

   public EthernetHubPort(EthernetHub hub) {
      _hub      = hub;
      _receiver = null;
   }

   @Override
   public void registerReceiver(PacketReceiver receiver) {
      _receiver = receiver;
   }

   @Override
   public void send(final EthernetPacket packet) {
      _hub.carry(packet, this);
   }

   public final void deliver(final EthernetPacket packet) {
      if (_receiver != null) {
         _receiver.receive(packet);
      }
   }

   public void dispose() {
   }

}
