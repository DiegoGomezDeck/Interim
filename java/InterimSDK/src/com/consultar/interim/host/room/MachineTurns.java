package com.consultar.interim.host.room;

import java.util.ArrayList;
import java.util.List;

public class MachineTurns {

   private final ArrayList<SteppedMachine> _machines;

   public MachineTurns(final List<SteppedMachine> machines) {
      _machines = new ArrayList<>(machines);
   }

   public final void step() {
      for (SteppedMachine machine : _machines) {
         if (!machine.isHalted()) {
            machine.step();
         }
      }
   }

   public void dispose() {
   }

}
