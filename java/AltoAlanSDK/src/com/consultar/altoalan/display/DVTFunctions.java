package com.consultar.altoalan.display;

import com.consultar.altoalan.cpu.MicroInstruction;
import com.consultar.altoalan.cpu.Registers;
import com.consultar.altoalan.cpu.SpecialFunction2;
import com.consultar.altoalan.cpu.Task;

public class DVTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return f2 == DVTFunctions.EVENFIELD;
   }

   public static final SpecialFunction2 EVENFIELD = SpecialFunction2.TASK_SPECIFIC_10;

   public DVTFunctions(DisplayController controller) {
      super(controller, Task.DVT);
   }

   @Override
   public int executeF2(final MicroInstruction instruction, short bus, Registers loadableRegisters) {
      return condition(_controller.evenfield());
   }

   @Override
   public void switchedTo() {
      removeWakeup();
   }

}
