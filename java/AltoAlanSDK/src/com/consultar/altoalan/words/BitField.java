package com.consultar.altoalan.words;

public class BitField {

   private final int _offset;
   private final int _mask;

   public BitField(int offset, int width) {
      _offset = offset;
      _mask   = (1 << width) - 1;
   }

   public final int extractFrom(int word) {
      return Word16.fromUnsignedInt(word >>> _offset) & 0xFFFF & _mask;
   }

   public final boolean isSetIn(int word) {
      return extractFrom(word) != 0;
   }

   public void dispose() {
   }

}
