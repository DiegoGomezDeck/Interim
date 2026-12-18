package com.consultar.altoalan.ethernet;

public class NoPacketEncapsulation implements PacketEncapsulation {

   @Override
   public void registerReceiver(PacketReceiver receiver) {
   }

   @Override
   public void send(final EthernetPacket packet) {
   }

   public void dispose() {
   }

}
