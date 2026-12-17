package com.consultar.altoalan.display;

public class DisplayFIFO {

   private static final int CAPACITY   = 16;
   private static final int FULL_WORDS = 15;

   private short[] _words = new short[16];
   private int     _first;
   private int     _count;

   public DisplayFIFO() {
      _first = 0;
      _count = 0;
      for (int i = 0; i < DisplayFIFO.CAPACITY; i++) {
         _words[i] = (short) 0;
      }
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final boolean isFull() {
      return _count >= DisplayFIFO.FULL_WORDS;
   }

   public final void load(short word) {
      if (_count == DisplayFIFO.CAPACITY) {
         take();
      }
      _words[(_first + _count) % DisplayFIFO.CAPACITY] = word;
      _count++;
   }

   public final short take() {
      final short word = _words[_first];
      _first = (_first + 1) % DisplayFIFO.CAPACITY;
      _count--;
      return word;
   }

   public final void clear() {
      _first = 0;
      _count = 0;
   }

   public void dispose() {
   }

}
