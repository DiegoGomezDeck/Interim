package com.consultar.interim.cpu;

import com.consultar.interim.memory.AltoIIMemoryInterface;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.MemoryInterface;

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
