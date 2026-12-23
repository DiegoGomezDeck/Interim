package com.consultar.interim.words;

public class Word16Field {

   private final int _offset;
   private final int _mask;

   public Word16Field(int offset, int width) {
      _offset = offset;
      _mask   = (1 << width) - 1;
   }

   public final int extractFrom(short word) {
      return ((word & 0xFFFF) >> _offset) & _mask;
   }

   public final boolean isSetIn(short word) {
      return extractFrom(word) != 0;
   }

   public final short wordOf(int value) {
      return Word16.fromInt(value << _offset);
   }

   public void dispose() {
   }

}
