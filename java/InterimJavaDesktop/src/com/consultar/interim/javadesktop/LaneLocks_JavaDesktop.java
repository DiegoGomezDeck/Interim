package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;

public class LaneLocks_JavaDesktop implements RoomLock {

   private final List<LaneLock_JavaDesktop> _lanes = new ArrayList<>();

   public LaneLocks_JavaDesktop(final int lanes) {
      for (int lane = 0; lane < lanes; lane++) {
         _lanes.add(new LaneLock_JavaDesktop());
      }
   }

   public LaneLock_JavaDesktop lane(final int index) {
      return _lanes.get(index);
   }

   @Override
   public void dispose() {
   }

   @Override
   public void lock() {
      for (final LaneLock_JavaDesktop lane : _lanes) {
         lane.lock();
      }
   }

   @Override
   public void unlock() {
      for (int lane = _lanes.size() - 1; lane >= 0; lane--) {
         _lanes.get(lane).unlock();
      }
   }

}
