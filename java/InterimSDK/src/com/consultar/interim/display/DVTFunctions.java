package com.consultar.interim.display;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;

public class DVTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return f2 == DVTFunctions.EVENFIELD;
   }

   @Override
   protected int executeDefinedF2(final MicroInstruction instruction, short bus) {
      return condition(_controller.evenfield());
   }

   public static final SpecialFunction2 EVENFIELD = SpecialFunction2.TASK_SPECIFIC_10;

   public DVTFunctions(DisplayController controller) {
      super(controller, Task.DVT);
   }

   @Override
   public void switchedTo() {
      removeWakeup();
   }

}
