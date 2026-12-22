package com.consultar.interim.orbit;

public class NoROSAdapter implements ROSInterface {

   private static final int NO_STATUS = 0;

   @Override
   public void command(short word) {
   }

   @Override
   public int statusNibble(int address) {
      return NoROSAdapter.NO_STATUS;
   }

   public void dispose() {
   }

}
