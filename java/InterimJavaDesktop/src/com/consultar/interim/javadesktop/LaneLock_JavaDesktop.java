package com.consultar.interim.javadesktop;

import java.util.concurrent.locks.*;
import com.consultar.interim.host.room.*;

public class LaneLock_JavaDesktop implements RoomLock {

   private final ReentrantLock _turn = new ReentrantLock();
   private final ReentrantLock _lane = new ReentrantLock();

   @Override
   public void dispose() {
   }

   @Override
   public void lock() {
      _turn.lock();
      try {
         _lane.lock();
      }
      finally {
         _turn.unlock();
      }
   }

   public boolean tryLock() {
      return _lane.tryLock();
   }

   @Override
   public void unlock() {
      _lane.unlock();
   }

}
