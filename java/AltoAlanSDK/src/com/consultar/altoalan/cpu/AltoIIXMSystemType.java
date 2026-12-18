package com.consultar.altoalan.cpu;

import com.consultar.altoalan.memory.AltoIIMemoryInterface;
import com.consultar.altoalan.memory.MainMemory;
import com.consultar.altoalan.memory.MemoryInterface;

public class AltoIIXMSystemType implements SystemType {

   @Override
   public MemoryInterface newMemoryInterface(MainMemory mainMemory) {
      return new AltoIIMemoryInterface(mainMemory);
   }

   @Override
   public boolean blocks(final MicroInstruction instruction, Task task) {
      return instruction.f1() == SpecialFunction1.BLOCK;
   }

   public void dispose() {
   }

}
