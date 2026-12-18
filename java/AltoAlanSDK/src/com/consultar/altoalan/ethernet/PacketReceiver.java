package com.consultar.altoalan.ethernet;

public interface PacketReceiver {

   void dispose();

   void receive(final EthernetPacket packet);

}
