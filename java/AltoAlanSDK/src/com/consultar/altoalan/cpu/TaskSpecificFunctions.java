package com.consultar.altoalan.cpu;

public interface TaskSpecificFunctions {

   void dispose();

   boolean isEmulated(final MicroInstruction instruction);

   int rsel(final MicroInstruction instruction, final Registers registers);

   short busSource(BusSource bs);

   void executeF1(SpecialFunction1 f1, short bus);

   int executeF2(SpecialFunction2 f2, short bus, Registers registers);

   void block();

   void switchedTo();

}
