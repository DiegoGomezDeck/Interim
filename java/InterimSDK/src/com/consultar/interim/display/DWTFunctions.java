package com.consultar.interim.display;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;

public class DWTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return f2 == DWTFunctions.LOAD_DDR;
   }

   public static final SpecialFunction2 LOAD_DDR = SpecialFunction2.TASK_SPECIFIC_10;

   public DWTFunctions(DisplayController controller) {
      super(controller, Task.DWT);
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      _controller.loadDDR(bus);
      return DisplayTaskFunctions.NO_MODIFIER;
   }

   @Override
   public void block() {
      _controller.blockDWT();
   }

}
