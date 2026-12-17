package com.consultar.altoalan.cpu;

public interface MicroInstructionMemory {

   void dispose();

   MicroInstruction read(int address);

}
