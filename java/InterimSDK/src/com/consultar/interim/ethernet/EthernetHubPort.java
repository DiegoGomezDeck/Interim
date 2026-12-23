package com.consultar.interim.ethernet;

import com.consultar.interim.words.RingIndex;

public class EthernetHubPort implements EthernetTransceiver {

   private static final int  WORDS_ON_CABLE = 4;
   private static final long NO_CYCLE       = -1;

   private final EthernetHub             _hub;
   private NoEthernetTransceiverObserver _noObserver;
   private EthernetTransceiverObserver   _observer;
   private boolean                       _transmitting;
   private boolean                       _collisionDetected;
   private long                          _signalStart;
   private long                          _signalEnd;
   private short[]                       _words        = new short[4];
   private long[]                        _wordArrivals = new long[4];
   private RingIndex                     _ring;

   private void stopTransmitting() {
      _transmitting = false;
      _signalEnd    = _hub.cycles() + EthernetHub.PROPAGATION_CYCLES + EthernetTiming.BIT_CYCLES;
      forgetWordsAfter(_signalEnd);
   }

   private void forgetWordsAfter(long cycle) {
      while (!_ring.isEmpty() && _wordArrivals[_ring.lastSlot()] > cycle) {
         _ring.removeLast();
      }
   }

   public EthernetHubPort(EthernetHub hub) {
      _hub               = hub;
      _noObserver        = new NoEthernetTransceiverObserver();
      _observer          = _noObserver;
      _transmitting      = false;
      _collisionDetected = false;
      _signalStart       = EthernetHubPort.NO_CYCLE;
      _signalEnd         = EthernetHubPort.NO_CYCLE;
      _ring              = new RingIndex(EthernetHubPort.WORDS_ON_CABLE);
      for (int word = 0; word < EthernetHubPort.WORDS_ON_CABLE; word++) {
         _words[word]        = (short) 0;
         _wordArrivals[word] = EthernetHubPort.NO_CYCLE;
      }
   }

   @Override
   public void attach(EthernetTransceiverObserver observer) {
      _observer = observer;
   }

   @Override
   public boolean carrier() {
      return _hub.carrierAt(this);
   }

   @Override
   public void transmit(short word) {
      final long cycle = _hub.cycles() + EthernetHub.PROPAGATION_CYCLES;
      if (!_transmitting) {
         _transmitting      = true;
         _collisionDetected = false;
         _signalStart       = cycle;
         _signalEnd         = EthernetHubPort.NO_CYCLE;
         _hub.transmissionStarted();
      }
      final int last = _ring.addSlot();
      _words[last]        = word;
      _wordArrivals[last] = cycle + EthernetTiming.FIRST_WORD_CYCLES;
   }

   @Override
   public void endTransmission() {
      stopTransmitting();
   }

   @Override
   public void abortTransmission() {
      stopTransmitting();
   }

   public final boolean startsSignalAt(long cycle) {
      return _signalStart == cycle;
   }

   public final boolean endsSignalAt(long cycle) {
      return _signalEnd == cycle;
   }

   public final boolean isSignallingAt(long cycle) {
      return _signalStart != EthernetHubPort.NO_CYCLE && _signalStart <= cycle && (_signalEnd == EthernetHubPort.NO_CYCLE || cycle < _signalEnd);
   }

   public final boolean hasWordAt(long cycle) {
      return !_ring.isEmpty() && _wordArrivals[_ring.firstSlot()] <= cycle;
   }

   public final boolean isTransmitting() {
      return _transmitting;
   }

   public final boolean isBusyAt(long cycle) {
      return _transmitting || !_ring.isEmpty() || cycle < _signalEnd;
   }

   public final short takeWord() {
      final short word = _words[_ring.firstSlot()];
      _ring.removeFirst();
      return word;
   }

   public final void carrierStarted() {
      _observer.carrierStarted();
   }

   public final void wordReceived(short word) {
      _observer.wordReceived(word);
   }

   public final void carrierEnded() {
      _observer.carrierEnded();
   }

   public final void collisionDetected() {
      if (!_collisionDetected) {
         _observer.collisionDetected();
      }
      _collisionDetected = true;
   }

   public void dispose() {
   }

}
