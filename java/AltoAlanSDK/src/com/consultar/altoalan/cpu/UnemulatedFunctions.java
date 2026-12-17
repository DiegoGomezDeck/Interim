package com.consultar.altoalan.cpu;

public class UnemulatedFunctions implements TaskSpecificFunctions {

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
   public short busSource(BusSource bs) {
      throw new RuntimeException("task-specific bus source not emulated yet");
   }

   @Override
   public void executeF1(SpecialFunction1 f1, short bus) {
      throw new RuntimeException("task-specific F1 not emulated yet");
   }

   @Override
   public int executeF2(SpecialFunction2 f2, short bus, Registers registers) {
      throw new RuntimeException("task-specific F2 not emulated yet");
   }

   @Override
   public void block() {
      throw new RuntimeException("BLOCK not emulated yet");
   }

   @Override
   public void switchedTo() {
   }

   public void dispose() {
   }

}
