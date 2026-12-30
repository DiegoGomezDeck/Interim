package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;

class RoomRunnerSpy implements RoomRunner {

   final List<String> calls = new ArrayList<>();

   @Override
   public void dispose() {
   }

   @Override
   public RoomLock lock() {
      return new RoomLockSpy();
   }

   @Override
   public void start(final List<SteppedMachine> stepped, final List<CycledMachine> cycled, final RoomClock clock) {
      calls.add("start");
   }

   @Override
   public void frame() {
      calls.add("frame");
   }

   @Override
   public void awaitSilence() {
      calls.add("await silence");
   }

   @Override
   public void stop() {
      calls.add("stop");
   }

}
