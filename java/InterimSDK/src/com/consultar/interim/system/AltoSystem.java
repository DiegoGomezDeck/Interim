package com.consultar.interim.system;

import com.consultar.interim.cpu.ConstantPROMs;
import com.consultar.interim.cpu.DispatchPROMChip;
import com.consultar.interim.cpu.MicrocodePROMs;
import com.consultar.interim.cpu.SystemType;
import com.consultar.interim.input.InputDevices;
import com.consultar.interim.memory.IOArea;
import com.consultar.interim.memory.MainMemory;

public abstract class AltoSystem {

   private static final int CONSTANT_PROMS = 4;

   public void dispose() {
   }

   public abstract MicrocodePROMs microcodePROMs();

   public abstract ConstantPROMs constantPROMs();

   public abstract DispatchPROMChip dispatchPROMChip();

   public abstract SystemType systemType();

   public abstract MainMemory newMainMemory(IOArea ioArea);

   public abstract InputDevices newInputDevices();

   public abstract String promFolder();

   public final int proms() {
      return microcodePROMs().proms() + AltoSystem.CONSTANT_PROMS;
   }

   public final String prom(int index) {
      if (index < microcodePROMs().proms()) {
         return microcodePROMs().prom(index);
      }
      return constantPROMs().prom(index - microcodePROMs().proms());
   }

}
