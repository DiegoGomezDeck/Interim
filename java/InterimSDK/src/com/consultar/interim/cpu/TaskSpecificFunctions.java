package com.consultar.interim.cpu;

public interface TaskSpecificFunctions {

   void dispose();

   boolean isEmulated(final MicroInstruction instruction);

   void answer(final MicroInstruction instruction, final Registers registers, TaskAnswers answers);

   short executeBS(final MicroInstruction instruction, Registers loadableRegisters);

   int executeF1(SpecialFunction1 f1, short bus);

   int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters);

   void block();

   void switchedTo();

   void executing();

}
