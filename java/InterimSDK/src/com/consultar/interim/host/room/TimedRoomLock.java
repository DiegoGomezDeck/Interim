package com.consultar.interim.host.room;

import com.consultar.interim.host.session.MillisClock;

public class TimedRoomLock implements RoomLock {

   private final RoomLock         _lock;
   private final MillisClock      _clock;
   private final RoomLockObserver _observer;

   public TimedRoomLock(RoomLock lock, MillisClock clock, RoomLockObserver observer) {
      _lock     = lock;
      _clock    = clock;
      _observer = observer;
   }

   @Override
   public void lock() {
      final double startMillis = _clock.nowMillis();
      _lock.lock();
      final double waitedMillis = _clock.nowMillis() - startMillis;
      if (waitedMillis >= GlobalMembersTimedRoomLock.SEEN_WAIT_MILLIS) {
         _observer.hostWaited(waitedMillis);
      }
   }

   @Override
   public void unlock() {
      _lock.unlock();
   }

   public void dispose() {
   }

}
