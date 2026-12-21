package com.consultar.interim.display;

import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.words.Word16;

public class DHTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return f2 == DHTFunctions.EVENFIELD || f2 == DHTFunctions.SETMODE;
   }

   @Override
   protected int executeDefinedF2(final MicroInstruction instruction, short bus) {
      if (instruction.f2() == DHTFunctions.EVENFIELD) {
         return condition(_controller.evenfield());
      }
      _controller.setmode(bus);
      return condition(Word16.isNegative(bus));
   }

   public static final SpecialFunction2 EVENFIELD = SpecialFunction2.TASK_SPECIFIC_10;
   public static final SpecialFunction2 SETMODE   = SpecialFunction2.TASK_SPECIFIC_11;

   public DHTFunctions(DisplayController controller) {
      super(controller, Task.DHT);
   }

   @Override
   public void block() {
      _controller.blockDHT();
   }

   @Override
   public void switchedTo() {
      removeWakeup();
   }

}
