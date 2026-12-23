package com.consultar.interim.display;

import com.consultar.interim.cpu.AddressModifier;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;

public class DWTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return f2 == DWTFunctions.LOAD_DDR;
   }

   @Override
   protected int executeDefinedF2(final MicroInstruction instruction, short bus) {
      _controller.loadDDR(bus);
      return AddressModifier.NONE;
   }

   public static final SpecialFunction2 LOAD_DDR = SpecialFunction2.TASK_SPECIFIC_10;

   public DWTFunctions(DisplayController controller) {
      super(controller, Task.DWT);
   }

   @Override
   public void block() {
      _controller.blockDWT();
   }

}
