package com.consultar.interim.host.session;

import com.consultar.interim.ethernet.PacketEncapsulation;

public interface EthernetCable extends PacketEncapsulation {

   void receivePending();

   void dropPending();

   void dispose();

}
