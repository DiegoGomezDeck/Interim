package com.consultar.altoalan.disk;

public class KSECFunctions extends DiskFunctions {

   private static final int NO_MODIFIER = 0;

   @Override
   protected int initModifier() {
      return KSECFunctions.NO_MODIFIER;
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
      _controller.disableSeclate();
   }

}
