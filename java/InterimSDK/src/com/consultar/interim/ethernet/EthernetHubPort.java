package com.consultar.interim.ethernet;

import com.consultar.interim.timing.CycleClock;

public class EthernetHubPort implements EthernetTransceiver, CycleClock {

   private static final short NO_WORD = (short) 0;

   private NoEthernetTransceiverObserver _noObserver;
   private EthernetTransceiverObserver   _observer;
   private long                          _cycles;
   private boolean                       _transmitting;
   private boolean                       _collisionDetected;
   private long                          _lastWordArrival;
   private int                           _signalsHeard;
   private EthernetCableQueue            _sent;
   private EthernetCableQueue            _arriving;

   private long lastBitArrival() {
      return _cycles + EthernetHub.PROPAGATION_CYCLES + EthernetTiming.BIT_CYCLES;
   }

   private void stopTransmitting(long arrival, EthernetCableEvent event) {
      if (_transmitting) {
         _transmitting = false;
         _sent.forgetAfter(arrival);
         _sent.add(arrival, event, EthernetHubPort.NO_WORD);
      }
   }

   private void hearNext() {
      final EthernetCableEvent event = _arriving.nextEvent();
      final short              word  = _arriving.nextWord();
      _arriving.removeNext();
      if (event == EthernetCableEvent.SIGNAL_STARTED) {
         _signalsHeard++;
      }
      else if (event == EthernetCableEvent.SIGNAL_ENDED) {
         _signalsHeard--;
      }
      else if (event == EthernetCableEvent.PACKET_STARTED) {
         _observer.carrierStarted();
      }
      else if (event == EthernetCableEvent.PACKET_WORD) {
         _observer.wordReceived(word);
      }
      else {
         _observer.carrierEnded(EthernetPacketEnd.forValue(word));
      }
   }

   private void detectCollision() {
      if (_transmitting && !_collisionDetected && carrier()) {
         _observer.collisionDetected();
         _collisionDetected = true;
      }
   }

   public EthernetHubPort() {
      _noObserver        = new NoEthernetTransceiverObserver();
      _observer          = _noObserver;
      _cycles            = 0;
      _transmitting      = false;
      _collisionDetected = false;
      _lastWordArrival   = 0;
      _signalsHeard      = 0;
      _sent              = new EthernetCableQueue();
      _arriving          = new EthernetCableQueue();
   }

   public final void pluggedAt(long cycle) {
      _cycles = cycle;
   }

   @Override
   public void attach(EthernetTransceiverObserver observer) {
      _observer = observer;
   }

   @Override
   public boolean carrier() {
      return _signalsHeard > 0;
   }

   @Override
   public void transmit(short word) {
      final long arrival = _cycles + EthernetHub.PROPAGATION_CYCLES;
      if (!_transmitting) {
         _transmitting      = true;
         _collisionDetected = false;
         _sent.add(arrival, EthernetCableEvent.SIGNAL_STARTED, EthernetHubPort.NO_WORD);
      }
      _lastWordArrival = arrival + EthernetTiming.FIRST_WORD_CYCLES;
      _sent.add(_lastWordArrival, EthernetCableEvent.PACKET_WORD, word);
   }

   @Override
   public void endTransmission() {
      final long arrival = lastBitArrival();
      stopTransmitting(arrival > _lastWordArrival ? arrival : _lastWordArrival, EthernetCableEvent.SIGNAL_ENDED);
   }

   @Override
   public void abortTransmission() {
      stopTransmitting(lastBitArrival(), EthernetCableEvent.SIGNAL_CUT);
   }

   @Override
   public long cycles() {
      return _cycles;
   }

   public final void cycle() {
      _cycles++;
      hearArrived();
   }

   public final void hearArrived() {
      while (_arriving.isDueAt(_cycles)) {
         hearNext();
      }
      detectCollision();
   }

   public final EthernetCableQueue sent() {
      return _sent;
   }

   public final EthernetCableQueue arriving() {
      return _arriving;
   }

   public final boolean isSilent() {
      return !_transmitting && !carrier() && _sent.isEmpty() && _arriving.isEmpty();
   }

   public void dispose() {
   }

}
