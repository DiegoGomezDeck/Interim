package com.consultar.interim.cpu;

import com.consultar.interim.memory.PARTWakeup;
import com.consultar.interim.microcode.Task;

public class PriorityEncoderPARTWakeup implements PARTWakeup {

   private final PriorityEncoder _wakeups;

   public PriorityEncoderPARTWakeup(PriorityEncoder wakeups) {
      _wakeups = wakeups;
   }

   @Override
   public void wakePART() {
      _wakeups.assertWakeup(Task.PART);
   }

   public void dispose() {
   }

}
