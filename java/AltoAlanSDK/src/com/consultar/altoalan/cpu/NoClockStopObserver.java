package com.consultar.altoalan.cpu;

public class NoClockStopObserver implements ClockStopObserver {

   @Override
   public void clockStopCoincidesWithMemoryWait(Task task, int address) {
   }

   public void dispose() {
   }

}
