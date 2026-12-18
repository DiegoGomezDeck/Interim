package com.consultar.altoalan.ethernet;

import com.consultar.altoalan.words.Word16;

public class UDPEncapsulationFrame {

   public static final int  CONTRALTO_PORT = 42424;
   private static final int LENGTH_BYTES   = 2;
   private static final int MIN_BYTES      = 4;
   private static final int MAX_BYTES      = UDPEncapsulationFrame.LENGTH_BYTES + 2 * EthernetPacket.MAX_WORDS;
   private static final int BYTE_BITS      = 8;
   private static final int BYTE_MASK      = 0xFF;

   private int[] _bytes = new int[8194];
   private int   _length;

   private void appendWord(short word) {
      appendByte((word & 0xFFFF) >> UDPEncapsulationFrame.BYTE_BITS);
      appendByte(word & 0xFFFF & UDPEncapsulationFrame.BYTE_MASK);
   }

   private short wordAt(int index) {
      return Word16.fromInt((_bytes[index] << UDPEncapsulationFrame.BYTE_BITS) | _bytes[index + 1]);
   }

   private int packetLength() {
      return _length < UDPEncapsulationFrame.LENGTH_BYTES ? 0 : wordAt(0) & 0xFFFF;
   }

   public UDPEncapsulationFrame() {
      _length = 0;
      for (int index = 0; index < UDPEncapsulationFrame.MAX_BYTES; index++) {
         _bytes[index] = 0;
      }
   }

   public final int length() {
      return _length;
   }

   public final int byteAt(int index) {
      return _bytes[index];
   }

   public final void clear() {
      _length = 0;
   }

   public final void appendByte(int value) {
      if (_length == UDPEncapsulationFrame.MAX_BYTES) {
         return;
      }
      _bytes[_length] = value & UDPEncapsulationFrame.BYTE_MASK;
      _length++;
   }

   public final void encode(final EthernetPacket packet) {
      clear();
      appendWord(Word16.fromInt(packet.length()));
      for (int index = 0; index < packet.length(); index++) {
         appendWord(packet.word(index));
      }
   }

   public final boolean holdsPacket() {
      return _length >= UDPEncapsulationFrame.MIN_BYTES && UDPEncapsulationFrame.LENGTH_BYTES + 2 * packetLength() <= _length;
   }

   public final void decodeInto(EthernetPacket packet) {
      packet.clear();
      for (int index = 0; index < packetLength(); index++) {
         packet.append(wordAt(UDPEncapsulationFrame.LENGTH_BYTES + 2 * index));
      }
   }

   public void dispose() {
   }

}
