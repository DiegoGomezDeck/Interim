package com.consultar.interim.display;

import com.consultar.interim.cpu.AddressModifier;
import com.consultar.interim.cpu.MicroInstruction;
import com.consultar.interim.cpu.SpecialFunction2;
import com.consultar.interim.microcode.Task;

public class MRTFunctions extends DisplayTaskFunctions {

   @Override
   protected boolean definesF2(SpecialFunction2 f2) {
      return false;
   }

   @Override
   protected int executeDefinedF2(final MicroInstruction instruction, short bus) {
      return AddressModifier.NONE;
   }

   public MRTFunctions(DisplayController controller) {
      super(controller, Task.MRT);
   }

}
