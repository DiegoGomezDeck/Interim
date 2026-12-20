package com.consultar.interim.cpu;

import com.consultar.interim.words.Bits;
import com.consultar.interim.words.Conversions;

public class DispatchPROM implements DispatchMemory {

   private static final int DISPATCHES        = 256;
   private static final int ADDRESS_LINES     = 8;
   private static final int ALL_ADDRESS_LINES = 0377;
   private static final int NIBBLE            = 0xF;

   private int[] _dispatches = new int[256];

   private static int promAddress(int address) {
      return Conversions.toInt(Bits.reversed(Conversions.toUnsignedInt(address), DispatchPROM.ADDRESS_LINES)) ^ DispatchPROM.ALL_ADDRESS_LINES;
   }

   public DispatchPROM(PROMImages proms, DispatchPROMChip chip) {
      final String prom = chip.prom();
      PROMNibbles.require(proms, prom, DispatchPROM.DISPATCHES, "dispatch");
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
