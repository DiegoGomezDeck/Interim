package com.consultar.altoalan.cpu;

public interface ClockStopObserver {

   void dispose();

   void clockStopCoincidesWithMemoryWait(Task task, int address);

}
