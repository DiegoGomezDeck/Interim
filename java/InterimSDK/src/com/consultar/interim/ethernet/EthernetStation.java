package com.consultar.interim.ethernet;

public interface EthernetStation {

   void dispose();

   void plugInto(EthernetTransceiver transceiver);

   void cycle();

   boolean isHalted();

}
