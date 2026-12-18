package com.consultar.altoalan.cpu;

public class NewDispatchPROMChip implements DispatchPROMChip {

   private static final int DATA_LINES = 4;
   private static final int ALL_ONES   = 0xF;

   @Override
   public String prom() {
      return "ACSOURCE.NEW";
   }

   @Override
   public int dispatchOf(int dataLines) {
      int reversed = 0;
      for (int line = 0; line < NewDispatchPROMChip.DATA_LINES; line++) {
         reversed |= ((dataLines >>> line) & 1) << (NewDispatchPROMChip.DATA_LINES - 1 - line);
      }
      return reversed ^ NewDispatchPROMChip.ALL_ONES;
   }

   public void dispose() {
   }

}
