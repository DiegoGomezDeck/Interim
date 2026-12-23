package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.microcode.Tasks;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class PriorityEncoder {

   private boolean[] _wakeup = new boolean[16];

   public PriorityEncoder() {
      for (int task = 0; task < Tasks.COUNT; task++) {
         _wakeup[task] = false;
      }
      _wakeup[Task.EMULATOR.getValue()] = true;
   }

   public final void assertWakeup(Task task) {
      _wakeup[task.getValue()] = true;
   }

   public final void removeWakeup(Task task) {
      if (task == Task.EMULATOR) {
         throw new RuntimeException("the emulator task is always requesting wakeup");
      }
      _wakeup[task.getValue()] = false;
   }

   public final boolean hasWakeup(Task task) {
      return _wakeup[task.getValue()];
   }

   public final Task highestPriorityTask() {
      int task = Tasks.COUNT - 1;
      while (!_wakeup[task]) {
         task--;
      }
      return Task.forValue(task);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("wakeup");
      for (int task = 0; task < Tasks.COUNT; task++) {
         writer.appendBool(_wakeup[task]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("wakeup", Tasks.COUNT);
      for (int task = 0; task < Tasks.COUNT; task++) {
         _wakeup[task] = reader.nextBool(_wakeup[task]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
