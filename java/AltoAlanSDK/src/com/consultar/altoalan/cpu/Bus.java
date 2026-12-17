package com.consultar.altoalan.cpu;

public class Bus {

   private static final short ZERO       = (short) 0;
   private static final short ALL_ONES   = (short) 0xFFFF;
   private static final short IDLE_MOUSE = (short) 0177760;

   public final short drive(BusSource bs, short r) {
      switch (bs) {
      case READ_R:
         return r;
      case LOAD_R:
         return Bus.ZERO;
      case NONE:
         return Bus.ALL_ONES;
      case READ_MOUSE:
         return Bus.IDLE_MOUSE;
      default:
         throw new RuntimeException("bus source not emulated yet");
      }
   }

   public void dispose() {
   }

}
