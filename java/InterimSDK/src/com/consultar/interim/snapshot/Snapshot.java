package com.consultar.interim.snapshot;

public class Snapshot {

   private static final int CAPACITY = 010000000;

   private short[] _words = new short[2097152];
   private int     _size;

   public Snapshot() {
      _size = 0;
      for (int i = 0; i < Snapshot.CAPACITY; i++) {
         _words[i] = (short) 0;
      }
   }

   public final int size() {
      return _size;
   }

   public final short word(int index) {
      if (index < 0 || index >= _size) {
         throw new RuntimeException("the snapshot has no word " + String.valueOf(index));
      }
      return _words[index];
   }

   public final void append(short word) {
      if (_size == Snapshot.CAPACITY) {
         throw new RuntimeException("the snapshot is full");
      }
      _words[_size] = word;
      _size++;
   }

   public final void replace(int index, short word) {
      _words[index] = word;
   }

   public void dispose() {
   }

}
