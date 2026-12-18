package com.consultar.altoalan.input;

public class MouseMoves {

   public static final int CAPACITY = 64;

   private int[] _dxs = new int[64];
   private int[] _dys = new int[64];
   private int   _first;
   private int   _count;

   private int slot(int index) {
      return (_first + index) % MouseMoves.CAPACITY;
   }

   private boolean isFull() {
      return _count == MouseMoves.CAPACITY;
   }

   private void addToLast(int dx, int dy) {
      final int last = slot(_count - 1);
      _dxs[last] = _dxs[last] + dx;
      _dys[last] = _dys[last] + dy;
   }

   public MouseMoves() {
      _first = 0;
      _count = 0;
   }

   public final boolean isEmpty() {
      return _count == 0;
   }

   public final void add(int dx, int dy) {
      if (isFull()) {
         addToLast(dx, dy);
         return;
      }
      final int last = slot(_count);
      _dxs[last] = dx;
      _dys[last] = dy;
      _count++;
   }

   public final int firstDX() {
      return _dxs[_first];
   }

   public final int firstDY() {
      return _dys[_first];
   }

   public final void removeFirst() {
      _first = slot(1);
      _count--;
   }

   public void dispose() {
   }

}
