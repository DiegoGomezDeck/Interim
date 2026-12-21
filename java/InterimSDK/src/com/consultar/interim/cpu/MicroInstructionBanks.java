package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class MicroInstructionBanks {

   private static final short ALL_ONES = (short) 0177777;

   private final MicroInstructionMemory     _rom0;
   private final ControlRAM                 _ram;
   private final ControlMemoryConfiguration _configuration;
   private MicroInstructionBank[]           _banks = new MicroInstructionBank[16];
   private short                            _resetModeRegister;

   public MicroInstructionBanks(MicroInstructionMemory rom0, ControlRAM ram, ControlMemoryConfiguration configuration) {
      _rom0              = rom0;
      _ram               = ram;
      _configuration     = configuration;
      _resetModeRegister = MicroInstructionBanks.ALL_ONES;
      reset();
   }

   public final MicroInstructionMemory rom0() {
      return _rom0;
   }

   public final MicroInstructionBank bank(Task task) {
      return _banks[task.getValue()];
   }

   public final short resetModeRegister() {
      return _resetModeRegister;
   }

   public final void loadResetModeRegister(short bus) {
      _resetModeRegister = bus;
   }

   public final MicroInstruction read(Task task, int address) {
      if (bank(task) == MicroInstructionBank.ROM0) {
         return _rom0.read(address);
      }
      return _ram.read(bank(task), address);
   }

   public final void switchMode(Task task, int next) {
      _banks[task.getValue()] = _configuration.switchMode(bank(task), next);
   }

   public final void reset() {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _banks[task] = (_resetModeRegister & 0xFFFF & (1 << task)) != 0 ? MicroInstructionBank.ROM0 : MicroInstructionBank.RAM0;
      }
      _resetModeRegister = MicroInstructionBanks.ALL_ONES;
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         writer.writeInt(_banks[task].getValue());
      }
      writer.writeWord(_resetModeRegister);
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _banks[task] = MicroInstructionBank.forValue(reader.readInt());
      }
      _resetModeRegister = reader.readWord();
   }

   public void dispose() {
   }

}
