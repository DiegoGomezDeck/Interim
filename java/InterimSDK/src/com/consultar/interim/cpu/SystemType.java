package com.consultar.interim.cpu;

import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.MemoryInterface;

public interface SystemType {

   void dispose();

   MemoryInterface newMemoryInterface(MainMemory mainMemory);

   boolean clearsWAKEMRT(final MicroInstruction instruction);

}
