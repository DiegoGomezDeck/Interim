package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.concurrent.*;
import java.util.concurrent.atomic.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.room.*;

class ThreadFrameTimers_JavaDesktopTest {

   private static final int  FRAMES            = 3;
   private static final long WAIT_MILLISECONDS = 100;
   private static final long A_SECOND          = 1000;

   private final ThreadFrameTimers_JavaDesktop timers = new ThreadFrameTimers_JavaDesktop();

   @Test
   void aTimerRunsNoFrameBeforeItStarts() throws InterruptedException {
      final AtomicInteger frames = new AtomicInteger();
      final FrameTimer    timer  = timers.timerOf(frames::incrementAndGet);
      Thread.sleep(WAIT_MILLISECONDS);
      assertEquals(0, frames.get());
      timer.stop();
   }

   @Test
   void startedItRunsItsFramesOneAfterAnotherOnAThreadOfItsOwn() throws InterruptedException {
      final CountDownLatch          frames = new CountDownLatch(FRAMES);
      final AtomicReference<Thread> thread = new AtomicReference<>();
      final FrameTimer              timer  = timers.timerOf(() -> {
         thread.set(Thread.currentThread());
         frames.countDown();
      });
      timer.start();
      assertTrue(frames.await(A_SECOND, TimeUnit.MILLISECONDS));
      timer.stop();
      assertNotSame(Thread.currentThread(), thread.get());
   }

   @Test
   void stoppedItRunsNoFrameAgainAndTheFrameItWasRunningIsOver() throws InterruptedException {
      final AtomicInteger  frames  = new AtomicInteger();
      final AtomicBoolean  running = new AtomicBoolean();
      final CountDownLatch started = new CountDownLatch(1);
      final FrameTimer     timer   = timers.timerOf(() -> {
         running.set(true);
         started.countDown();
         frames.incrementAndGet();
         sleep();
         running.set(false);
      });
      timer.start();
      assertTrue(started.await(A_SECOND, TimeUnit.MILLISECONDS));
      timer.stop();
      assertFalse(running.get());
      final int stoppedAt = frames.get();
      Thread.sleep(WAIT_MILLISECONDS);
      assertEquals(stoppedAt, frames.get());
   }

   private static void sleep() {
      try {
         Thread.sleep(WAIT_MILLISECONDS / 4);
      }
      catch (final InterruptedException interrupted) {
         Thread.currentThread().interrupt();
      }
   }

}
