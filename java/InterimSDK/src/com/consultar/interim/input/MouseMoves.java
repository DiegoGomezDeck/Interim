package com.consultar.interim.input;

public class MouseMoves {

   public static final int CAPACITY = 64;

   private int[]     _dxs = new int[64];
   private int[]     _dys = new int[64];
   private RingIndex _ring;

   private void addToLast(int dx, int dy) {
      final int last = _ring.lastSlot();
      _dxs[last] = _dxs[last] + dx;
      _dys[last] = _dys[last] + dy;
   }

   public MouseMoves() {
      _ring = new RingIndex(MouseMoves.CAPACITY);
   }

   public final boolean isEmpty() {
      return _ring.isEmpty();
   }

   public final void add(int dx, int dy) {
      if (_ring.isFull()) {
         addToLast(dx, dy);
         return;
      }
      final int last = _ring.addSlot();
      _dxs[last] = dx;
      _dys[last] = dy;
   }

   public final int firstDX() {
      return _dxs[_ring.firstSlot()];
   }

   public final int firstDY() {
      return _dys[_ring.firstSlot()];
   }

   public final void removeFirst() {
      _ring.removeFirst();
   }

   public void dispose() {
   }

}
