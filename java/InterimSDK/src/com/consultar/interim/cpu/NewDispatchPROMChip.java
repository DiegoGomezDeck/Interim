package com.consultar.interim.cpu;

import com.consultar.interim.words.Bits;

public class NewDispatchPROMChip implements DispatchPROMChip {

   private static final int DATA_LINES = 4;
   private static final int ALL_ONES   = 0xF;

   @Override
   public String prom() {
      return "ACSOURCE.NEW";
   }

   @Override
   public int dispatchOf(int dataLines) {
      return Bits.reversed(dataLines, NewDispatchPROMChip.DATA_LINES) ^ NewDispatchPROMChip.ALL_ONES;
   }

   public void dispose() {
   }

}
