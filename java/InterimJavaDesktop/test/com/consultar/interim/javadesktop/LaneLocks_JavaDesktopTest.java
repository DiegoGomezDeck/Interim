package com.consultar.interim.javadesktop;

import static com.consultar.interim.javadesktop.LaneLock_JavaDesktopTest.*;
import static org.junit.jupiter.api.Assertions.*;

import java.util.concurrent.*;
import org.junit.jupiter.api.*;

class LaneLocks_JavaDesktopTest {

   private static final long WAIT_MILLISECONDS = 50;

   @Test
   void eachLaneOfTheRoomHasALockOfItsOwn() throws InterruptedException {
      final LaneLocks_JavaDesktop locks = new LaneLocks_JavaDesktop(2);
      assertNotSame(locks.lane(0), locks.lane(1));
      locks.lane(0).lock();
      assertTrue(isFreeOnAnotherThread(locks.lane(1)));
      locks.lane(0).unlock();
   }

   @Test
   void lockedItHoldsTheLockOfEveryLaneAndUnlockedItFreesThemAll() throws InterruptedException {
      final LaneLocks_JavaDesktop locks = new LaneLocks_JavaDesktop(3);
      locks.lock();
      assertFalse(isFreeOnAnotherThread(locks.lane(0)));
      assertFalse(isFreeOnAnotherThread(locks.lane(1)));
      assertFalse(isFreeOnAnotherThread(locks.lane(2)));
      locks.unlock();
      assertTrue(isFreeOnAnotherThread(locks.lane(0)));
      assertTrue(isFreeOnAnotherThread(locks.lane(2)));
   }

   @Test
   void toLockTheRoomItWaitsForALaneThatIsSteppingToFinishItsStep() throws InterruptedException {
      final LaneLocks_JavaDesktop locks    = new LaneLocks_JavaDesktop(2);
      final CountDownLatch        locked   = new CountDownLatch(1);
      final LaneLock_JavaDesktop  stepping = locks.lane(1);
      stepping.lock();
      final Thread host = new Thread(() -> {
         locks.lock();
         locked.countDown();
         locks.unlock();
      });
      host.start();
      assertFalse(locked.await(WAIT_MILLISECONDS, TimeUnit.MILLISECONDS));
      stepping.unlock();
      assertTrue(locked.await(WAIT_MILLISECONDS * 20, TimeUnit.MILLISECONDS));
      host.join();
   }

}
