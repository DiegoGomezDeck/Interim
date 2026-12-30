package com.consultar.interim.host.session;

import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.ethernet.EthernetTransceiverObserver;

public class PoweredTransceiver implements EthernetTransceiver {

   private final EthernetTransceiver _cable;
   private boolean                   _isTransmitting;

   public PoweredTransceiver(EthernetTransceiver cable) {
      _cable          = cable;
      _isTransmitting = false;
   }

   @Override
   public void attach(EthernetTransceiverObserver observer) {
      _cable.attach(observer);
   }

   @Override
   public boolean carrier() {
      return _cable.carrier();
   }

   @Override
   public void transmit(short word) {
      _isTransmitting = true;
      _cable.transmit(word);
   }

   @Override
   public void endTransmission() {
      _isTransmitting = false;
      _cable.endTransmission();
   }

   @Override
   public void abortTransmission() {
      _isTransmitting = false;
      _cable.abortTransmission();
   }

   public final void powerOff() {
      if (_isTransmitting) {
         abortTransmission();
      }
   }

   public void dispose() {
   }

}
