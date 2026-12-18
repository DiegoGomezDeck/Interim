package com.consultar.altoalan.cpu;

public class UnemulatedFunctions implements TaskSpecificFunctions {

   private static final short ALL_ONES = (short) 0177777;

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && instruction.f1() != SpecialFunction1.BLOCK
            && !instruction.hasTaskSpecificF2();
   }

   @Override
   public int rsel(final MicroInstruction instruction, final Registers registers) {
      return instruction.rsel();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      throw new RuntimeException("task-specific bus source not emulated yet");
   }

   @Override
   public short f1BusSource(final MicroInstruction instruction) {
      return UnemulatedFunctions.ALL_ONES;
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      throw new RuntimeException("task-specific F1 not emulated yet");
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      throw new RuntimeException("task-specific F2 not emulated yet");
   }

   @Override
   public boolean replacesLoadR(final MicroInstruction instruction) {
      return false;
   }

   @Override
   public void block() {
      throw new RuntimeException("BLOCK not emulated yet");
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
