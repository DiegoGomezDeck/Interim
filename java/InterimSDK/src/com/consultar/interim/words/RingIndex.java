package com.consultar.interim.words;

public class RingIndex {

   private final int _capacity;
   private int       _first;
   private int       _count;

   public RingIndex(int capacity) {
      _capacity = capacity;
      _first    = 0;
      _count    = 0;
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final boolean isFull() {
      return _count == _capacity;
   }

   public final int count() {
      return _count;
   }

   public final int slot(int index) {
      return (_first + index) % _capacity;
   }

   public final int firstSlot() {
      return _first;
   }

   public final int lastSlot() {
      return slot(_count - 1);
   }

   public final int addSlot() {
      final int added = slot(_count);
      _count++;
      return added;
   }

   public final void removeFirst() {
      _first = slot(1);
      _count--;
   }

   public final void removeLast() {
      _count--;
   }

   public final void clear() {
      _first = 0;
      _count = 0;
   }

   public void dispose() {
   }

}
