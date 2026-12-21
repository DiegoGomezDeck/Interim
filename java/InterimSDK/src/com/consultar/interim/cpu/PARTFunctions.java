package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;

public class PARTFunctions implements TaskSpecificFunctions {

   private final PriorityEncoder _wakeups;

   public PARTFunctions(PriorityEncoder wakeups) {
      _wakeups = wakeups;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && !instruction.hasTaskSpecificF2();
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      throw new RuntimeException("the parity task defines no task-specific bus source");
   }

   @Override
   public short busAND(final MicroInstruction instruction) {
      return Bus.UNDRIVEN;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      throw new RuntimeException("the parity task defines no task-specific F1");
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      throw new RuntimeException("the parity task defines no task-specific F2");
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return false;
   }

   @Override
   public void block() {
   }

   @Override
   public void switchedTo() {
      _wakeups.removeWakeup(Task.PART);
   }

   @Override
   public void executing() {
      _wakeups.removeWakeup(Task.PART);
   }

   public void dispose() {
   }

}
