package com.consultar.interim.host.session;

import com.consultar.interim.ethernet.EthernetPacket;
import com.consultar.interim.ethernet.PacketReceiver;

public class NoEthernetCable implements EthernetCable {

   @Override
   public void registerReceiver(PacketReceiver unused1) {
   }

   @Override
   public void send(final EthernetPacket unused1) {
   }

   @Override
   public void receivePending() {
   }

   @Override
   public void dropPending() {
   }

   public void dispose() {
   }

}
