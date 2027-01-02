package com.consultar.interim.ethernet;

public class EthernetTransceiverSignals implements EthernetTransceiverObserver {

   private EthernetController _controller;

   public EthernetTransceiverSignals() {
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void carrierStarted() {
      _controller.carrierStarted();
   }

   @Override
   public void wordReceived(short word) {
      _controller.wordReceived(word);
   }

   @Override
   public void carrierEnded(EthernetPacketEnd end) {
      _controller.carrierEnded(end);
   }

   @Override
   public void collisionDetected() {
      _controller.collisionDetected();
   }

   public void dispose() {
   }

}
