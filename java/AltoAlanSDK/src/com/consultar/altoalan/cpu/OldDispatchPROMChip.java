package com.consultar.altoalan.cpu;

public class OldDispatchPROMChip implements DispatchPROMChip {

   private static final int ALL_ONES = 0xF;

   @Override
   public String prom() {
      return "ACSOURCE.OLD";
   }

   @Override
   public int dispatchOf(int dataLines) {
      return dataLines ^ OldDispatchPROMChip.ALL_ONES;
   }

   public void dispose() {
   }

}
