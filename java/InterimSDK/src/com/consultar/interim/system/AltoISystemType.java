package com.consultar.interim.system;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.SystemType;
import com.consultar.interim.memory.AltoIMemoryInterface;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.MemoryInterface;

public class AltoISystemType implements SystemType {

   @Override
   public MemoryInterface newMemoryInterface(MainMemory mainMemory) {
      return new AltoIMemoryInterface(mainMemory);
   }

   @Override
   public boolean clearsWAKEMRT(final MicroInstruction instruction) {
      return instruction.startsRefresh();
   }

   public void dispose() {
   }

}
