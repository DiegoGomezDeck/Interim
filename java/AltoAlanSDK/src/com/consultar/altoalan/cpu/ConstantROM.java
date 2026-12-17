package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16;

public class ConstantROM implements ConstantMemory {

   private static final int   CONSTANTS    = 256;
   private static final int   ADDRESS_BITS = 8;
   private static final int   NIBBLE_BITS  = 4;
   private static final int   NIBBLE       = 0xF;
   private static final short ALL_ONES     = (short) 0177777;
   private static final int   BUS_0_TO_3   = 0;
   private static final int   BUS_4_TO_7   = 4;
   private static final int   BUS_8_TO_11  = 8;
   private static final int   BUS_12_TO_15 = 12;

   private short[] _constants = new short[256];

   private void load(PROMImages proms, final String prom, int firstBit) {
      if (proms.size(prom) != ConstantROM.CONSTANTS) {
         throw new RuntimeException("a constant PROM holds 256 nibbles");
      }
      for (int address = 0; address < ConstantROM.CONSTANTS; address++) {
         final int nibble = ConstantROM.reversed(proms.read(prom, ConstantROM.promAddress(address)) & ConstantROM.NIBBLE);
         _constants[address] = Word16.fromUnsignedInt(_constants[address] & 0xFFFF & ~(nibble << (Word16.BITS - ConstantROM.NIBBLE_BITS - firstBit)));
      }
   }

   private static int reversed(int nibble) {
      int result = 0;
      for (int line = 0; line < ConstantROM.NIBBLE_BITS; line++) {
         result |= ((nibble >>> line) & 1) << (ConstantROM.NIBBLE_BITS - 1 - line);
      }
      return result;
   }

   private static int promAddress(int address) {
      int[] promLineOfBit = { 7, 2, 1, 0, 3, 4, 5, 6 };
      int   result        = 0;
      for (int bit = 0; bit < ConstantROM.ADDRESS_BITS; bit++) {
         result |= ((address >> bit) & 1) << promLineOfBit[bit];
      }
      return result;
   }

   public ConstantROM(PROMImages proms) {
      for (int address = 0; address < ConstantROM.CONSTANTS; address++) {
         _constants[address] = ConstantROM.ALL_ONES;
      }
      load(proms, "C0", ConstantROM.BUS_0_TO_3);
      load(proms, "C1", ConstantROM.BUS_4_TO_7);
      load(proms, "C2", ConstantROM.BUS_8_TO_11);
      load(proms, "C3", ConstantROM.BUS_12_TO_15);
   }

   @Override
   public short read(int address) {
      return _constants[address];
   }

   public void dispose() {
   }

}
