package com.consultar.interim.cpu;

import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.MemoryInterface;
import com.consultar.interim.microcode.Task;

public interface SystemType {

   void dispose();

   MemoryInterface newMemoryInterface(MainMemory mainMemory);

   boolean blocks(final MicroInstruction instruction, Task task);

   boolean clearsWAKEMRT(final MicroInstruction instruction);

}
