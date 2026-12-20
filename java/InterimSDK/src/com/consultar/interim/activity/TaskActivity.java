package com.consultar.interim.activity;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.microcode.Task;

public class TaskActivity {

   private int[] _cycles = new int[16];

   public TaskActivity() {
      clear();
   }

   public final int cycles(Task task) {
      return _cycles[task.getValue()];
   }

   public final int countedCycles() {
      int counted = 0;
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         counted += _cycles[task];
      }
      return counted;
   }

   public final void countCycle(Task task) {
      _cycles[task.getValue()]++;
   }

   public final void clear() {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _cycles[task] = 0;
      }
   }

   public void dispose() {
   }

}
