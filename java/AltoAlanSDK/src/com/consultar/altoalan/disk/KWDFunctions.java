package com.consultar.altoalan.disk;

public class KWDFunctions extends DiskFunctions {

   private static final int INIT_MODIFIER = 037;
   private static final int NO_MODIFIER   = 0;

   @Override
   protected int initModifier() {
      return _controller.wdinit() ? KWDFunctions.INIT_MODIFIER : KWDFunctions.NO_MODIFIER;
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
