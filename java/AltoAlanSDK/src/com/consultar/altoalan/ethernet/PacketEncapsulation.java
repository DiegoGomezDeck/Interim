package com.consultar.altoalan.ethernet;

public interface PacketEncapsulation {

   void dispose();

   void registerReceiver(PacketReceiver receiver);

   void send(final EthernetPacket packet);

}
