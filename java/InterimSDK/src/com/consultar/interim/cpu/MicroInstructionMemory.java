package com.consultar.interim.cpu;

public interface MicroInstructionMemory {

   void dispose();

   MicroInstruction read(int address);

}
