package com.consultar.interim.ethernet;

public class EthernetPacket {

   public static final int   MAX_WORDS           = 4096;
   public static final short UNCOMPUTED_CHECKSUM = (short) 0177777;

   private short[] _words = new short[4096];
   private int     _length;

   public EthernetPacket() {
      _length = 0;
      for (int index = 0; index < EthernetPacket.MAX_WORDS; index++) {
         _words[index] = (short) 0;
      }
   }

   public final int length() {
      return _length;
   }

   public final short word(int index) {
      return _words[index];
   }

   public final void append(short word) {
      if (_length == EthernetPacket.MAX_WORDS) {
         return;
      }
      _words[_length] = word;
      _length++;
   }

   public final void removeLast() {
      if (_length > 0) {
         _length--;
      }
   }

   public final void clear() {
      _length = 0;
   }

   public final void copyFrom(final EthernetPacket packet) {
      clear();
      for (int index = 0; index < packet.length(); index++) {
         append(packet.word(index));
      }
   }

   public void dispose() {
   }

}
