package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;

class FrameTimersFake implements FrameTimers_JavaDesktop {

   private static final class Timer implements FrameTimer {

      private final Runnable _frame;
      private boolean        _isRunning = false;

      Timer(final Runnable frame) {
         _frame = frame;
      }

      void fire() {
         if (_isRunning) {
            _frame.run();
         }
      }

      @Override
      public void dispose() {
      }

      @Override
      public void start() {
         _isRunning = true;
      }

      @Override
      public void stop() {
         _isRunning = false;
      }

   }

   private final List<Timer> _timers = new ArrayList<>();

   @Override
   public FrameTimer timerOf(final Runnable frame) {
      final Timer timer = new Timer(frame);
      _timers.add(timer);
      return timer;
   }

   int size() {
      return _timers.size();
   }

   void fire(final int timer) {
      _timers.get(timer).fire();
   }

}
