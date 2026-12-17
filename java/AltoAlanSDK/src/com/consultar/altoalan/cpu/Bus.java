package com.consultar.altoalan.cpu;

public class Bus {

   private static final short ZERO     = (short) 0;
   private static final short ALL_ONES = (short) 0xFFFF;

   public final short drive(BusSource bs, short r) {
      switch (bs) {
      case READ_R:
         return r;
      case LOAD_R:
         return Bus.ZERO;
      case NONE:
         return Bus.ALL_ONES;
      default:
         throw new RuntimeException("bus source not emulated yet");
      }
   }

   public void dispose() {
   }

}
