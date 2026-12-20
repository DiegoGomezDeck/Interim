package com.consultar.interim.words;

public class WordFIFO {

   private static final int CAPACITY = 16;

   private short[] _words = new short[16];
   private int     _first;
   private int     _count;

   public WordFIFO() {
      _first = 0;
      _count = 0;
      for (int i = 0; i < WordFIFO.CAPACITY; i++) {
         _words[i] = (short) 0;
      }
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final boolean isFull() {
      return _count == WordFIFO.CAPACITY;
   }

   public final int count() {
      return _count;
   }

   public final short first() {
      return _words[_first];
   }

   public final short word(int index) {
      return _words[(_first + index) % WordFIFO.CAPACITY];
   }

   public final void load(short word) {
      if (isFull()) {
         take();
      }
      _words[(_first + _count) % WordFIFO.CAPACITY] = word;
      _count++;
   }

   public final short take() {
      final short word = first();
      _first = (_first + 1) % WordFIFO.CAPACITY;
      _count = (_count + WordFIFO.CAPACITY - 1) % WordFIFO.CAPACITY;
      return word;
   }

   public final void clear() {
      _first = 0;
      _count = 0;
   }

   public void dispose() {
   }

}
