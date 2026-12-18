package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Conversions;

public class DispatchPROM implements DispatchMemory {

   private static final int DISPATCHES        = 256;
   private static final int ADDRESS_LINES     = 8;
   private static final int ALL_ADDRESS_LINES = 0377;
   private static final int NIBBLE            = 0xF;

   private int[] _dispatches = new int[256];

   private static int promAddress(int address) {
      int reversed = 0;
      for (int bit = 0; bit < DispatchPROM.ADDRESS_LINES; bit++) {
         reversed |= ((address >> bit) & 1) << (DispatchPROM.ADDRESS_LINES - 1 - bit);
      }
      return reversed ^ DispatchPROM.ALL_ADDRESS_LINES;
   }

   public DispatchPROM(PROMImages proms, DispatchPROMChip chip) {
      final String prom = chip.prom();
      if (proms.size(prom) != DispatchPROM.DISPATCHES) {
         throw new RuntimeException("a dispatch PROM holds 256 nibbles");
      }
      for (int address = 0; address < DispatchPROM.DISPATCHES; address++) {
         _dispatches[address] = Conversions.toInt(chip.dispatchOf(proms.read(prom, DispatchPROM.promAddress(address)) & DispatchPROM.NIBBLE));
      }
   }

   @Override
   public int read(int address) {
      return _dispatches[address];
   }

   public void dispose() {
   }

}
