package com.consultar.altoalan.cpu;

import com.consultar.altoalan.memory.MainMemory;
import com.consultar.altoalan.memory.MemoryInterface;

public interface SystemType {

   void dispose();

   MemoryInterface newMemoryInterface(MainMemory mainMemory);

   boolean blocks(final MicroInstruction instruction, Task task);

}
