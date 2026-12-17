package com.consultar.altoalan.cpu;

public class MicroInstructionBanks {

   private final MicroInstructionMemory _rom0;
   private final MicroInstructionMemory _ram0;
   private MicroInstructionBank[]       _banks = new MicroInstructionBank[16];

   public MicroInstructionBanks(MicroInstructionMemory rom0, MicroInstructionMemory ram0) {
      _rom0 = rom0;
      _ram0 = ram0;
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _banks[task] = MicroInstructionBank.ROM0;
      }
   }

   public final MicroInstructionBank bank(Task task) {
      return _banks[task.getValue()];
   }

   public final MicroInstruction read(Task task, int address) {
      if (bank(task) == MicroInstructionBank.RAM0) {
         return _ram0.read(address);
      }
      return _rom0.read(address);
   }

   public final void switchMode(Task task) {
      _banks[task.getValue()] = bank(task) == MicroInstructionBank.ROM0 ? MicroInstructionBank.RAM0 : MicroInstructionBank.ROM0;
   }

   public void dispose() {
   }

}
