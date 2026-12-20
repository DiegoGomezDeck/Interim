package com.consultar.interim.ethernet;

public interface EthernetTransceiver {

   void dispose();

   void attach(EthernetTransceiverObserver observer);

   boolean carrier();

   void transmit(short word);

   void endTransmission();

   void abortTransmission();

}
