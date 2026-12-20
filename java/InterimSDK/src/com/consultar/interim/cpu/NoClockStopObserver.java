package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;

public class NoClockStopObserver implements ClockStopObserver {

   @Override
   public void clockStopCoincidesWithMemoryWait(Task task, int address) {
   }

   public void dispose() {
   }

}
