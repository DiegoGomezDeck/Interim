package com.consultar.interim.cpu;

public class NoDeviceFunctions implements TaskSpecificFunctions {

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return true;
   }

   @Override
   public void answer(final MicroInstruction instruction, final Registers registers, TaskAnswers answers) {
   }

   @Override
   public short executeBS(final MicroInstruction instruction, Registers loadableRegisters) {
      return Bus.UNDRIVEN;
   }

   @Override
   public int executeF1(SpecialFunction1 f1, short bus) {
      return AddressModifier.NONE;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return AddressModifier.NONE;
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
