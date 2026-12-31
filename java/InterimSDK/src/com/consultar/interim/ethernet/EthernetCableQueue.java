package com.consultar.interim.ethernet;

import com.consultar.interim.words.RingIndex;

public class EthernetCableQueue {

   public static final int  CAPACITY = 1024;
   public static final long NEVER    = 0x7FFFFFFFFFFFFFFFL;

   private long[]               _cycles = new long[1024];
   private EthernetCableEvent[] _events = new EthernetCableEvent[1024];
   private short[]              _words  = new short[1024];
   private RingIndex            _ring;

   public EthernetCableQueue() {
      _ring = new RingIndex(EthernetCableQueue.CAPACITY);
      for (int slot = 0; slot < EthernetCableQueue.CAPACITY; slot++) {
         _cycles[slot] = EthernetCableQueue.NEVER;
         _events[slot] = EthernetCableEvent.SIGNAL_STARTED;
         _words[slot]  = (short) 0;
      }
   }

   public final void add(long cycle, EthernetCableEvent event, short word) {
      if (_ring.isFull()) {
         throw new RuntimeException("more events on the Ethernet cable than it holds");
      }
      final int slot = _ring.addSlot();
      _cycles[slot] = cycle;
      _events[slot] = event;
      _words[slot]  = word;
   }

   public final boolean isEmpty() {
      return _ring.isEmpty();
   }

   public final long nextCycle() {
      return isEmpty() ? EthernetCableQueue.NEVER : _cycles[_ring.firstSlot()];
   }

   public final boolean isDueAt(long cycle) {
      return nextCycle() <= cycle;
   }

   public final EthernetCableEvent nextEvent() {
      return _events[_ring.firstSlot()];
   }

   public final short nextWord() {
      return _words[_ring.firstSlot()];
   }

   public final void removeNext() {
      _ring.removeFirst();
   }

   public final void forgetAfter(long cycle) {
      while (!isEmpty() && _cycles[_ring.lastSlot()] > cycle) {
         _ring.removeLast();
      }
   }

   public void dispose() {
   }

}
