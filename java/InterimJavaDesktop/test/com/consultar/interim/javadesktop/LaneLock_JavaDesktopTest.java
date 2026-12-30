package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import java.util.concurrent.*;
import org.junit.jupiter.api.*;

class LaneLock_JavaDesktopTest {

   private static final long WAIT_MILLISECONDS = 50;

   private final LaneLock_JavaDesktop lock = new LaneLock_JavaDesktop();

   static boolean isFreeOnAnotherThread(final LaneLock_JavaDesktop lock) throws InterruptedException {
      final boolean[] free  = { false };
      final Thread    other = new Thread(() -> {
         free[0] = lock.tryLock();
         if (free[0]) {
            lock.unlock();
         }
      });
      other.start();
      other.join();
      return free[0];
   }

   @Test
   void itIsFreeForAnotherThreadUntilItIsLockedAndAgainOnceItIsUnlocked() throws InterruptedException {
      assertTrue(isFreeOnAnotherThread(lock));
      lock.lock();
      assertFalse(isFreeOnAnotherThread(lock));
      lock.unlock();
      assertTrue(isFreeOnAnotherThread(lock));
   }

   @Test
   void aThreadThatWaitsForItTakesItBeforeTheThreadThatHeldItCanTakeItAgain() throws InterruptedException {
      final List<String>   order  = Collections.synchronizedList(new ArrayList<>());
      final CountDownLatch locked = new CountDownLatch(1);
      lock.lock();
      final Thread waiting = new Thread(() -> {
         lock.lock();
         order.add("waiting");
         locked.countDown();
         sleep();
         lock.unlock();
      });
      waiting.start();
      sleep();
      lock.unlock();
      lock.lock();
      order.add("holder");
      lock.unlock();
      waiting.join();
      assertEquals(List.of("waiting", "holder"), order);
   }

   private static void sleep() {
      try {
         Thread.sleep(WAIT_MILLISECONDS);
      }
      catch (final InterruptedException interrupted) {
         Thread.currentThread().interrupt();
      }
   }

}
