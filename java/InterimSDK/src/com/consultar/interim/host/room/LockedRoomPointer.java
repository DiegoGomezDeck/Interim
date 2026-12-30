package com.consultar.interim.host.room;

import com.consultar.interim.host.input.Pointer;

public class LockedRoomPointer implements Pointer {

   private final RoomFocus _focus;
   private final RoomLock  _lock;

   public LockedRoomPointer(RoomFocus focus, RoomLock lock) {
      _focus = focus;
      _lock  = lock;
   }

   @Override
   public void moveTo(int x, int y) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.pointer().moveTo(x, y);
      }
      finally {
         locked.unlock();
      }
   }

   @Override
   public void yieldMouse() {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.pointer().yieldMouse();
      }
      finally {
         locked.unlock();
      }
   }

   public void dispose() {
   }

}
