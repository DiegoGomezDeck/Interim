package com.consultar.interim.disk;

import com.consultar.interim.cpu.AddressModifier;

public class KSECFunctions extends DiskFunctions {

   @Override
   protected int initModifier() {
      return AddressModifier.NONE;
   }

   public KSECFunctions(DiskController controller) {
      super(controller);
   }

   @Override
   public void block() {
      _controller.blockKSEC();
   }

   @Override
   public void switchedTo() {
   }

}
