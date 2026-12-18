package com.consultar.altoalan.memory;

import com.consultar.altoalan.cpu.Task;

public interface MainMemory {

   void dispose();

   short read(int address, Task task, boolean extended);

   void write(int address, short word, Task task, boolean extended);

   void resetBankRegisters();

}
