package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;

class SteppedMachineSpy implements SteppedMachine {

   private final String       _name;
   private final List<String> _steps;

   SteppedMachineSpy(final String name, final List<String> steps) {
      _name  = name;
      _steps = steps;
   }

   @Override
   public void dispose() {
   }

   @Override
   public void step() {
      _steps.add(_name);
   }

   @Override
   public boolean isHalted() {
      return false;
   }

}
