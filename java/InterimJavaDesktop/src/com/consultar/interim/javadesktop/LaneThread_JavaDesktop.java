package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

public class LaneThread_JavaDesktop {

   private final LaneTurns            _turns;
   private final LaneLock_JavaDesktop _lock;
   private final FrameTimer           _timer;

   public LaneThread_JavaDesktop(final RoomLane lane, final List<SteppedMachine> stepped, final List<CycledMachine> cycled, final RoomClock clock, final LaneLock_JavaDesktop lock, final FrameTimers_JavaDesktop timers) {
      _turns = new LaneTurns(lane, stepped, cycled, clock);
      _lock  = lock;
      _timer = timers.timerOf(this::step);
   }

   private void step() {
      _lock.lock();
      try {
         _turns.step();
      }
      finally {
         _lock.unlock();
      }
   }

   public void start() {
      _timer.start();
   }

   public void awaitSilence() {
      _turns.awaitSilence();
   }

   public void stop() {
      _timer.stop();
   }

}
