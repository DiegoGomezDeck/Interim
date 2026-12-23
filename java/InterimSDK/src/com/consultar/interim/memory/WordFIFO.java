package com.consultar.interim.memory;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class WordFIFO {

   public static final int CAPACITY = 16;

   private short[] _words = new short[16];
   private int     _first;
   private int     _count;

   private int cell(int place) {
      return (_first + place) % WordFIFO.CAPACITY;
   }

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

   public final void load(short word) {
      if (isFull()) {
         take();
      }
      _words[cell(_count)] = word;
      _count++;
   }

   public final short take() {
      final short word = first();
      _first = cell(1);
      _count = (_count + WordFIFO.CAPACITY - 1) % WordFIFO.CAPACITY;
      return word;
   }

   public final void clear() {
      _first = 0;
      _count = 0;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt("count", _count);
      writer.openBlock("words");
      for (int place = 0; place < WordFIFO.CAPACITY; place++) {
         writer.appendWord(_words[cell(place)]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      _count = reader.readInt("count", _count);
      reader.openBlock("words", WordFIFO.CAPACITY);
      for (int place = 0; place < WordFIFO.CAPACITY; place++) {
         _words[cell(place)] = reader.nextWord(_words[cell(place)]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
