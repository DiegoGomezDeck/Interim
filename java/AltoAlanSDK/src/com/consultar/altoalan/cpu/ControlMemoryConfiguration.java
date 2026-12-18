package com.consultar.altoalan.cpu;

public interface ControlMemoryConfiguration {

   void dispose();

   MicroInstructionBank switchMode(MicroInstructionBank bank, int next);

   int banksel(short aluOutput);

   int sRegisterBank(short bus);

}
