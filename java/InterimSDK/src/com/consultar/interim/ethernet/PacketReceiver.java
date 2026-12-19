package com.consultar.interim.ethernet;

public interface PacketReceiver {

   void dispose();

   void receive(final EthernetPacket packet);

}
