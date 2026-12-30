package com.consultar.interim.javadesktop;

import java.util.concurrent.*;
import com.consultar.interim.host.room.*;

public class ThreadFrameTimer_JavaDesktop implements FrameTimer {

   private static final long FRAMES_PER_SECOND = 60;
   private static final long NANOS_OF_A_FRAME  = TimeUnit.SECONDS.toNanos(1) / FRAMES_PER_SECOND;
   private static final long SECONDS_TO_STOP   = 10;
   private static final long NO_DELAY          = 0;

   private final Runnable                 _frame;
   private final ScheduledExecutorService _thread = Executors.newSingleThreadScheduledExecutor(Thread.ofPlatform().name("Interim lane").daemon().factory());

   public ThreadFrameTimer_JavaDesktop(final Runnable frame) {
      _frame = frame;
   }

   @Override
   public void dispose() {
   }

   @Override
   public void start() {
      _thread.scheduleAtFixedRate(_frame, NO_DELAY, NANOS_OF_A_FRAME, TimeUnit.NANOSECONDS);
   }

   @Override
   public void stop() {
      _thread.shutdown();
      try {
         _thread.awaitTermination(SECONDS_TO_STOP, TimeUnit.SECONDS);
      }
      catch (final InterruptedException interrupted) {
         Thread.currentThread().interrupt();
      }
   }

}
