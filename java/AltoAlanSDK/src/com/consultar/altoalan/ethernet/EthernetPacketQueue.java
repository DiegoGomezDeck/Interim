package com.consultar.altoalan.ethernet;

public class EthernetPacketQueue {

   private static final int MAX_PACKETS = 32;
   private static final int MAX_WORDS   = EthernetPacketQueue.MAX_PACKETS * EthernetPacket.MAX_WORDS;

   private short[] _words   = new short[131072];
   private int[]   _lengths = new int[32];
   private int     _first;
   private int     _count;

   private int firstWordOf(int slot) {
      return slot * EthernetPacket.MAX_WORDS;
   }

   private void dropOldest() {
      _first = (_first + 1) % EthernetPacketQueue.MAX_PACKETS;
      _count--;
   }

   public EthernetPacketQueue() {
      _first = 0;
      _count = 0;
      for (int word = 0; word < EthernetPacketQueue.MAX_WORDS; word++) {
         _words[word] = (short) 0;
      }
      for (int slot = 0; slot < EthernetPacketQueue.MAX_PACKETS; slot++) {
         _lengths[slot] = 0;
      }
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final void enqueue(final EthernetPacket packet) {
      if (_count == EthernetPacketQueue.MAX_PACKETS) {
         dropOldest();
      }
      final int slot = (_first + _count) % EthernetPacketQueue.MAX_PACKETS;
      for (int word = 0; word < packet.length(); word++) {
         _words[firstWordOf(slot) + word] = packet.word(word);
      }
      _lengths[slot] = packet.length();
      _count++;
   }

   public final void dequeue(EthernetPacket packet) {
      packet.clear();
      for (int word = 0; word < _lengths[_first]; word++) {
         packet.append(_words[firstWordOf(_first) + word]);
      }
      dropOldest();
   }

   public final void clear() {
      _first = 0;
      _count = 0;
   }

   public void dispose() {
   }

}
