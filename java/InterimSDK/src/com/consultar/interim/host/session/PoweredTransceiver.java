package com.consultar.interim.host.session;

import com.consultar.interim.ethernet.EthernetPacketEnd;
import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.ethernet.EthernetTransceiverObserver;
import com.consultar.interim.ethernet.NoEthernetTransceiverObserver;
import com.consultar.interim.host.activity.CableActivity;

public class PoweredTransceiver implements EthernetTransceiver, EthernetTransceiverObserver {

   private final EthernetTransceiver     _cable;
   private NoEthernetTransceiverObserver _noObserver;
   private EthernetTransceiverObserver   _observer;
   private boolean                       _isTransmitting;
   private CableActivity                 _activity;

   public PoweredTransceiver(EthernetTransceiver cable) {
      _cable          = cable;
      _noObserver     = new NoEthernetTransceiverObserver();
      _observer       = _noObserver;
      _isTransmitting = false;
      _activity       = new CableActivity();
   }

   @Override
   public void attach(EthernetTransceiverObserver observer) {
      _observer = observer;
      _cable.attach(this);
   }

   @Override
   public boolean carrier() {
      return _cable.carrier();
   }

   @Override
   public void transmit(short word) {
      _isTransmitting = true;
      _activity.wordSent();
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

   @Override
   public void carrierStarted() {
      _observer.carrierStarted();
   }

   @Override
   public void wordReceived(short word) {
      _activity.wordReceived();
      _observer.wordReceived(word);
   }

   @Override
   public void carrierEnded(EthernetPacketEnd end) {
      _observer.carrierEnded(end);
   }

   @Override
   public void collisionDetected() {
      _activity.collided();
      _observer.collisionDetected();
   }

   public final void powerOff() {
      if (_isTransmitting) {
         abortTransmission();
      }
   }

   public final CableActivity activity() {
      return _activity;
   }

   public final void startFrame() {
      _activity.startFrame();
   }

   public void dispose() {
   }

}
