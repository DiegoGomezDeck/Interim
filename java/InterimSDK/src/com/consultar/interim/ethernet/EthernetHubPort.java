package com.consultar.interim.ethernet;

public class EthernetHubPort implements EthernetTransceiver {

   private static final int  WORDS_ON_CABLE = 4;
   private static final long NO_CYCLE       = -1;

   private final EthernetHub           _hub;
   private EthernetTransceiverObserver _observer;
   private boolean                     _transmitting;
   private boolean                     _collisionDetected;
   private long                        _signalStart;
   private long                        _signalEnd;
   private short[]                     _words        = new short[4];
   private long[]                      _wordArrivals = new long[4];
   private int                         _firstWord;
   private int                         _wordCount;

   private void stopTransmitting() {
      _transmitting = false;
      _signalEnd    = _hub.cycles() + EthernetHub.PROPAGATION_CYCLES + EthernetTiming.BIT_CYCLES;
      forgetWordsAfter(_signalEnd);
   }

   private void forgetWordsAfter(long cycle) {
      while (_wordCount > 0 && _wordArrivals[(_firstWord + _wordCount - 1) % EthernetHubPort.WORDS_ON_CABLE] > cycle) {
         _wordCount--;
      }
   }

   public EthernetHubPort(EthernetHub hub) {
      _hub               = hub;
      _observer          = null;
      _transmitting      = false;
      _collisionDetected = false;
      _signalStart       = EthernetHubPort.NO_CYCLE;
      _signalEnd         = EthernetHubPort.NO_CYCLE;
      _firstWord         = 0;
      _wordCount         = 0;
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
      }
      final int last = (_firstWord + _wordCount) % EthernetHubPort.WORDS_ON_CABLE;
      _words[last]        = word;
      _wordArrivals[last] = cycle + EthernetTiming.FIRST_WORD_CYCLES;
      _wordCount++;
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
      return _wordCount > 0 && _wordArrivals[_firstWord] <= cycle;
   }

   public final boolean isTransmitting() {
      return _transmitting;
   }

   public final short takeWord() {
      final short word = _words[_firstWord];
      _firstWord = (_firstWord + 1) % EthernetHubPort.WORDS_ON_CABLE;
      _wordCount--;
      return word;
   }

   public final void carrierStarted() {
      if (_observer != null) {
         _observer.carrierStarted();
      }
   }

   public final void wordReceived(short word) {
      if (_observer != null) {
         _observer.wordReceived(word);
      }
   }

   public final void carrierEnded() {
      if (_observer != null) {
         _observer.carrierEnded();
      }
   }

   public final void collisionDetected() {
      if (!_collisionDetected && _observer != null) {
         _observer.collisionDetected();
      }
      _collisionDetected = true;
   }

   public void dispose() {
   }

}
