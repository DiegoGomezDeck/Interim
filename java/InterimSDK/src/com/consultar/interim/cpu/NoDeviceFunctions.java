package com.consultar.interim.cpu;

public class NoDeviceFunctions implements TaskSpecificFunctions {

   private static final int NO_MODIFIER = 0;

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
      return NoDeviceFunctions.NO_MODIFIER;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return NoDeviceFunctions.NO_MODIFIER;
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
   }

   @Override
   public void executing() {
   }

   public void dispose() {
   }

}
