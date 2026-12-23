package com.consultar.interim.system;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.SystemType;
import com.consultar.interim.memory.AltoIIMemoryInterface;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.MemoryInterface;

public class AltoIIXMSystemType implements SystemType {

   @Override
   public MemoryInterface newMemoryInterface(MainMemory mainMemory) {
      return new AltoIIMemoryInterface(mainMemory);
   }

   @Override
   public boolean clearsWAKEMRT(final MicroInstruction instruction) {
      return false;
   }

   public void dispose() {
   }

}
