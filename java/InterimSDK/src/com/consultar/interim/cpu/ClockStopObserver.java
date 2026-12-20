package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;

public interface ClockStopObserver {

   void dispose();

   void clockStopCoincidesWithMemoryWait(Task task, int address);

}
