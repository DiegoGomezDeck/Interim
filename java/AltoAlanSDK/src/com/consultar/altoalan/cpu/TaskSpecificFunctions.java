package com.consultar.altoalan.cpu;

public interface TaskSpecificFunctions {

   void dispose();

   boolean isEmulated(final MicroInstruction instruction);

   int rsel(final MicroInstruction instruction, final Registers registers);

   short executeBS(final MicroInstruction instruction, Registers loadableRegisters);

   short f1BusSource(final MicroInstruction instruction);

   void executeF1(SpecialFunction1 f1, short bus);

   int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters);

   boolean replacesLoadR(final MicroInstruction instruction);

   void block();

   void switchedTo();

   void executing();

}
