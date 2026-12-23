package com.consultar.interim.disk;

import com.consultar.interim.cpu.AddressModifier;

public class KWDFunctions extends DiskFunctions {

   private static final int INIT_MODIFIER = 037;

   @Override
   protected int initModifier() {
      return _controller.wdinit() ? KWDFunctions.INIT_MODIFIER : AddressModifier.NONE;
   }

   public KWDFunctions(DiskController controller) {
      super(controller);
   }

   @Override
   public void block() {
      _controller.blockKWD();
   }

   @Override
   public void switchedTo() {
   }

}
