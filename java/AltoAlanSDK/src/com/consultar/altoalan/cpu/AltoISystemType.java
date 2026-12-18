package com.consultar.altoalan.cpu;

import com.consultar.altoalan.memory.AltoIMemoryInterface;
import com.consultar.altoalan.memory.MainMemory;
import com.consultar.altoalan.memory.MemoryInterface;

public class AltoISystemType implements SystemType {

   private static final int R37 = 037;

   private static boolean refreshes(final MicroInstruction instruction, Task task) {
      return task == Task.MRT && instruction.f1() == SpecialFunction1.LOAD_MAR && instruction.rsel() == AltoISystemType.R37;
   }

   @Override
   public MemoryInterface newMemoryInterface(MainMemory mainMemory) {
      return new AltoIMemoryInterface(mainMemory);
   }

   @Override
   public boolean blocks(final MicroInstruction instruction, Task task) {
      return instruction.f1() == SpecialFunction1.BLOCK || AltoISystemType.refreshes(instruction, task);
   }

   public void dispose() {
   }

}
