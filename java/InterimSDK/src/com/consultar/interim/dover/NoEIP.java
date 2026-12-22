package com.consultar.interim.dover;

import com.consultar.interim.orbit.EIPInterface;

public class NoEIP implements EIPInterface {

   @Override
   public boolean slotTake() {
      return false;
   }

   @Override
   public int fa() {
      return 0;
   }

   @Override
   public short outputData() {
      return (short) 0;
   }

   public void dispose() {
   }

}
