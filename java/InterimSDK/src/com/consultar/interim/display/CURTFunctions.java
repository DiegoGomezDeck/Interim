package com.consultar.interim.display;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;

public class CURTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return f2 == CURTFunctions.LOAD_XPREG || f2 == CURTFunctions.LOAD_CSR;
   }

   public static final SpecialFunction2 LOAD_XPREG = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 LOAD_CSR   = SpecialFunction2.TASK_SPECIFIC_11;

   public CURTFunctions(DisplayController controller) {
      super(controller, Task.CURT);
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      if (instruction.f2() == CURTFunctions.LOAD_XPREG) {
         _controller.loadXPREG(bus);
      }
      else {
         _controller.loadCSR(bus);
      }
      return DisplayTaskFunctions.NO_MODIFIER;
   }

   @Override
   public void block() {
      _controller.blockCURT();
   }

   @Override
   public void switchedTo() {
      _controller.runCURT();
   }

}
