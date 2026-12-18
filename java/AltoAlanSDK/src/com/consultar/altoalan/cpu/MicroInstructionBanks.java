package com.consultar.altoalan.cpu;

public class MicroInstructionBanks {

   private static final short ALL_ONES       = (short) 0177777;
   private static final int   RAM_BANK_WORDS = 1024;

   private final MicroInstructionMemory _rom0;
   private final MicroInstructionMemory _ram;
   private ControlMemoryConfiguration   _configuration;
   private MicroInstructionBank[]       _banks = new MicroInstructionBank[16];
   private short                        _resetModeRegister;

   public MicroInstructionBanks(MicroInstructionMemory rom0, MicroInstructionMemory ram, ControlMemoryConfiguration configuration) {
      _rom0              = rom0;
      _ram               = ram;
      _configuration     = configuration;
      _resetModeRegister = MicroInstructionBanks.ALL_ONES;
      reset();
   }

   public final void configure(ControlMemoryConfiguration configuration) {
      _configuration = configuration;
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
      return _ram.read((bank(task).getValue() - MicroInstructionBank.RAM0.getValue()) * MicroInstructionBanks.RAM_BANK_WORDS + address);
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

   public void dispose() {
   }

}
