package com.consultar.interim.javadesktop;

import com.consultar.interim.cpu.*;

class RefusingFunctionsFake implements TaskSpecificFunctions {

   @Override
   public void dispose() {
   }

   @Override
   public boolean isEmulated(final MicroInstruction instruction) {
      return false;
   }

   @Override
   public void answer(final MicroInstruction instruction, final Registers registers, final TaskAnswers answers) {
      answers.refuse();
   }

   @Override
   public short executeBS(final MicroInstruction instruction, final Registers loadableRegisters) {
      return 0;
   }

   @Override
   public int executeF1(final SpecialFunction1 f1, final short bus) {
      return 0;
   }

   @Override
   public int executeF2(final MicroInstruction instruction, final short bus, final Registers loadableRegisters) {
      return 0;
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

}
