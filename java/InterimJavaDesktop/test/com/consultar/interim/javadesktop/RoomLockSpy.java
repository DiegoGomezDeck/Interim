package com.consultar.interim.javadesktop;

import com.consultar.interim.host.room.*;

class RoomLockSpy implements RoomLock {

   int locks = 0;

   private int _holds = 0;

   boolean isLocked() {
      return _holds > 0;
   }

   @Override
   public void dispose() {
   }

   @Override
   public void lock() {
      locks++;
      _holds++;
   }

   @Override
   public void unlock() {
      _holds--;
   }

}
