package com.consultar.interim.utilityport;

public class NoUtilityPortDevice implements UtilityPortDevice {

   @Override
   public void outputLatched(long cycle, short word) {
   }

   @Override
   public short inputLines(long cycle) {
      return UtilityPortDevice.UNDRIVEN;
   }

   public void dispose() {
   }

}
