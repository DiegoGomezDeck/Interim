package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class SRegisterFunctions {

   private static final int LREG = 0;

   private final ControlMemoryConfiguration _configuration;
   private int[]                            _banks = new int[16];

   public static final BusSource READ_SLOCATION = BusSource.TASK_SPECIFIC_3;
   public static final BusSource LOAD_SLOCATION = BusSource.TASK_SPECIFIC_4;

   public SRegisterFunctions(ControlMemoryConfiguration configuration) {
      _configuration = configuration;
      reset();
   }

   public final short executeBS(Task task, final MicroInstruction instruction, Registers loadableRegisters) {
      final int bank = _banks[task.getValue()];
      if (instruction.bs() == SRegisterFunctions.LOAD_SLOCATION) {
         loadableRegisters.loadS(bank, instruction.rsel(), loadableRegisters.m());
         return Bus.UNDRIVEN;
      }
      if (instruction.rsel() == SRegisterFunctions.LREG) {
         return loadableRegisters.m();
      }
      return loadableRegisters.s(bank, instruction.rsel());
   }

   public final void selectBank(Task task, short bus) {
      _banks[task.getValue()] = _configuration.sRegisterBank(bus);
   }

   public final void reset() {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _banks[task] = 0;
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         writer.writeInt(_banks[task]);
      }
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _banks[task] = reader.readInt();
      }
   }

   public void dispose() {
   }

}
