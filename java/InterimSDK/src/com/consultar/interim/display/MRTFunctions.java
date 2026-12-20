package com.consultar.interim.display;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;

public class MRTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return false;
   }

   public MRTFunctions(DisplayController controller) {
      super(controller, Task.MRT);
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      throw new RuntimeException("MRT defines no task-specific F2");
   }

}
