package com.consultar.interim.ethernet;

public interface EthernetTransceiverObserver {

   void dispose();

   void carrierStarted();

   void wordReceived(short word);

   void carrierEnded();

   void collisionDetected();

}
