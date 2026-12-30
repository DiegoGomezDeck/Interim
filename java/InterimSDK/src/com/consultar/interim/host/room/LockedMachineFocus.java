package com.consultar.interim.host.room;

public class LockedMachineFocus implements MachineFocus {

   private final MachineFocus _focus;
   private final RoomLock     _lock;

   public LockedMachineFocus(MachineFocus focus, RoomLock lock) {
      _focus = focus;
      _lock  = lock;
   }

   @Override
   public void focus(int machine) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.focus(machine);
      }
      finally {
         locked.unlock();
      }
   }

   @Override
   public void overview() {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.overview();
      }
      finally {
         locked.unlock();
      }
   }

   public void dispose() {
   }

}
