package com.consultar.interim.cpu;

import com.consultar.interim.microcode.Task;

public class PARTFunctions implements TaskSpecificFunctions {

   private static final int NO_MODIFIER = 0;

   private final PriorityEncoder _wakeups;

   public PARTFunctions(PriorityEncoder wakeups) {
      _wakeups = wakeups;
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return true;
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return Bus.UNDRIVEN;
   }

   @Override
   public short busAND(final MicroInstruction instruction) {
      return Bus.UNDRIVEN;
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      return PARTFunctions.NO_MODIFIER;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return PARTFunctions.NO_MODIFIER;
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
